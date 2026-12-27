/*
 * What the producers of enemies share: the plan that says when enemies come (EnemyGenerator), and the enemy that is thrown
 * and has not landed yet (ThrownEnemy). The header explains both.
 */
#include "game/enemies/generator.h"
#include "game/enemies/navigation_math.h"

using simd::Octaword;

typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* What a scene draws. */
struct Model {
    u8 unknown_00[0x50];
    NavMatrix place;                    /* 0x50 */
};

/* What a running effect is tied to. */
struct EffectAnchor {
    s32 frames;                         /* how many frames the effect still lives; -1: without an end */
    s32 ending;                         /* 0x04: how it ends then, 1 to 3, as the parameter of EffectHandle_stop; 0: it stays */
    const Vector *position, *direction, *size; /* 0x08: it follows them if they are not 0 */
    const NavMatrix *matrix;            /* 0x14 */
};

/* What a line through the stage hits first. */
struct LineHit {
    Vector point;
    u8 unknown_10[0x1C];
    bool found;
};

struct NavMesh;

extern "C" {
extern f32 game_pictureTime;                  /* seconds per frame */
extern f32 game_pictureRate;                  /* frames per second */
extern u8 gameRandom[];                 /* the random numbers of the game */
extern const void *ThrownEnemy_vtable[];
extern NavMesh *navGraph_enemies;             /* the triangles of the stage on which enemies walk */

s32 strncmp(const char *, const char *, u32);
f32 fastSin(f32 radians);
f32 fastCos(f32 radians);
s32 Random_int(void *random, s32 low, s32 high);         /* low <= n < high */
f32 Random_float(void *random, f32 low, f32 high);
u128 randomDirectionInSpace();                                       /* a random direction in space, length 1 */

s32 configPool_findTable(const char *file, s32 type);              /* finds a loaded table */
s32 ExdbGeneratorProfile_getTypeName();                                        /* the type of the tables genprof.exdb */
GeneratorProfile *ExdbGeneratorProfile_findRow(s32 table, Octaword name);

/* Both start a sound at a place; the first one checks the name before. */
s32 sound_playAt(const Octaword &sound, u128 position, s32, s32, s32, s32, s32, f32 volume);
s32 sound_playUnfilteredAt(const Octaword *sound, u128 position, s32, f32 volume);

/* effects */
void effects_playWithMatrix(EffectReference *out, const Octaword *name, const NavMatrix *place);  /* starts one */
s32 EffectHandle_isAlive(EffectReference *);                       /* whether it still runs */
NavMatrix *EffectHandle_placement(EffectReference *);                /* its place */
EffectAnchor *EffectHandle_following(EffectReference *);
void EffectPlacement_setMatrix(NavMatrix *out, const NavMatrix *in);    /* copies a matrix; the scale goes behind it */

/* matrices */
void Matrix_construct(NavMatrix *);                            /* the empty constructor */
NavMatrix *Matrix_multiply(NavMatrix *out, const NavMatrix *left, const NavMatrix *right);
NavMatrix *Matrix_fromQuaternion(NavMatrix *out, u128 quaternion);  /* the rotation of a quaternion */
u128 simd_withW(u128 vector, f32 w);                     /* the vector with another w */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);             /* a vector of four numbers */

/* models */
Model *Scene_createModel(Scene *, const Octaword *name, const NavMatrix *place, s32);   /* creates one */
void Scene_deleteModel(Scene *, Model *);                       /* deletes it */
void Model_setMatrix(Model *, const NavMatrix *place);
u8 Model_replaceTexture(Model *, const Octaword *texture, const Octaword *replacement);
void shadow_addBelow(u128 position, Entity *, f32 radius, f32 height); /* enters a round shadow for this frame */

/* the ball (navigation_bodies.h) */
void SoftBall_construct(SoftBall *);                             /* constructor */
void SoftBall_place(SoftBall *, const NavMatrix *place);
void SoftBall_move(SoftBall *);                             /* moves the points by their velocities */
void SoftBall_shift_u128(SoftBall *, u128 offset) __asm__("SoftBall_shift");                /* shifts the whole ball */
void SoftBall_addVelocity_u128(SoftBall *, u128 velocity) __asm__("SoftBall_addVelocity");              /* adds to all velocities; units per frame */
void SoftBall_setSpin_ref(SoftBall *, const NavMatrix &rotation) __asm__("SoftBall_setSpin");  /* sets the velocities of a rotation; the angle is for a frame */
void SoftBall_addSpin(SoftBall *, const NavMatrix *rotation);  /* adds them */
void SoftBall_keepShape(SoftBall *, f32 strength);               /* pulls the points back into the form of the ball */
void SoftBall_follow(SoftBall *, const SoftBall *next);       /* takes over the next frame */
/* Keeps the ball out of the walls and the ground. Returns the points that were behind one, a bit for each. */
s32 SoftBall_collide_s32(SoftBall *next, SoftBall *before, s32 bounce, Entity *finder, s32) __asm__("SoftBall_collide");
void SoftBall_getMatrix(const SoftBall *, NavMatrix *out);       /* its place and rotation */

/* the way over the triangles (navigation_walkers.h) */
void NavWalker_constructEmpty(NavWalker *);                            /* constructor */
void NavWalker_start(NavWalker *, NavTriangle *start, const Vector *position, f32 margin);
u128 NavWalker_move_u128(NavWalker *, const Vector *wanted) __asm__("NavWalker_move");      /* moves it; returns where it could get */
NavTriangle *NavGraph_findTriangle(NavMesh *, u128 point);          /* the triangle that contains a point, or 0 */
void LineHit_construct(LineHit *out, Floats from, Floats to, s32 kinds, s32, s32);   /* a line through the stage */

/* ---- Small functions ---- */

/*
 * A lottery: returns the place of one of the weights, each as probable as its share of the sum. -1 if all are 0.
 */
s32 enemyGenerator_drawWeighted(const s32 *weights, s32 count)
{
    s32 sum = 0;
    for (s32 i = 0; i < count; i++)
        sum += weights[i];
    if (sum == 0)
        return -1;
    s32 number = Random_int(gameRandom, 0, sum);
    sum = 0;
    for (s32 i = 0; i < count; i++) {
        sum += weights[i];
        if (number < sum)
            return i;
    }
    return -1;
}

/* The height of something thrown after the time t: a is half of the acceleration, b the speed at the start. Nobody calls it. */
f32 enemyGenerator_evaluateParabola(f32 a, f32 b, f32 t)
{
    return a * t * t + b * t;
}

/* Moves a running effect to a place. Called in each frame: the effect gets two more frames to live, so it ends by itself as
 * soon as nobody moves it. */
void enemyGenerator_moveEffect(EffectReference *effect, const NavMatrix *place, s32 ending)
{
    if (EffectHandle_isAlive(effect)) {
        EffectAnchor *anchor = EffectHandle_following(effect);
        anchor->ending = ending;
        anchor->frames = 2;
        anchor->matrix = 0;
        EffectPlacement_setMatrix(EffectHandle_placement(effect), place);
    }
}

/* Plays a sound at a place. Names that begin with STE or STT go straight to the player of the sounds, without the checks of
 * sound_playAt; what kind of sounds these are is not known. Nobody calls it. */
void enemyGenerator_playSound(const Octaword &sound, u128 position, f32 volume)
{
    if (strncmp((const char *)&sound, "STE", 3) == 0 || strncmp((const char *)&sound, "STT", 3) == 0) {
        Octaword name = sound;
        sound_playUnfilteredAt(&name, position, 0, volume);
    } else {
        sound_playAt(sound, position, 64, 64, 0, 0, 0, volume);
    }
}

/* ---- The plan of a producer ---- */

GeneratorProfile *generatorProfile_find(const Octaword *name)
{
    s32 table = configPool_findTable("genprof.exdb", ExdbGeneratorProfile_getTypeName());
    return ExdbGeneratorProfile_findRow(table, *name);
}

/* Called once, when the producer reads its options. Takes over the weights for the sizes of the groups. */
void EnemyGenerator_setProfile(EnemyGenerator *self, const Octaword *profileName)
{
    self->profile = generatorProfile_find(profileName);
    for (s32 i = 0; i < 16; i++) {
        /* matching device: the offset is calculated anew for each weight. */
        s32 offset = sizeof(s32);
        offset *= i;
        *(s32 *)((u8 *)self->weights + offset) = 0;
    }
    self->weights[0] = self->profile->plural_probability1;
    self->weights[1] = self->profile->plural_probability2;
    self->weights[2] = self->profile->plural_probability3;
    self->weights[3] = self->profile->plural_probability4;
    self->weights[4] = self->profile->plural_probability5;
    self->weights[5] = self->profile->plural_probability6;
    self->weights[6] = self->profile->plural_probability7;
    self->weights[7] = self->profile->plural_probability8;
    self->weights[8] = self->profile->plural_probability9;
    self->weights[9] = self->profile->plural_probability10;
}

/* Lets the listener make the next enemy of the group and sets the timer for what follows. */
void EnemyGenerator_generate(EnemyGenerator *self, u8 first)
{
    self->waiting = first;
    if (self->listener)
        self->listener->onGenerate(self, &self->profile->generation_enemy, first, self->remaining == 1);
    s32 *timer = &self->timer;
    f32 framesPerSecond = game_pictureRate;
    *timer = (s32)((--self->remaining == 0 ? self->profile->lottery_cycle : self->profile->generation_cycle)
                   * framesPerSecond);
    if (self->remaining == 0 && self->stopsAfterGroup)
        self->timer = -1;
}

/* Starts a group of so many enemies at once, whatever the lottery and enemy_max say. Does nothing while a group is running.
 * Afterwards the automatic mode stops after each group and needs EnemyGenerator_boot again. */
void EnemyGenerator_request(EnemyGenerator *self, s32 count)
{
    if (self->profile && self->remaining == 0) {
        self->remaining = count;
        self->stopsAfterGroup = true;
        EnemyGenerator_generate(self, true);
    }
}

/* The lottery. Starts a new group, or does nothing if there are enough enemies or generation_probability says no. */
void EnemyGenerator_drawLot(EnemyGenerator *self)
{
    s32 limit = 16;
    if (self->profile->enemy_max < 16)
        limit = self->profile->enemy_max;
    if (self->livingCount < limit && Random_int(gameRandom, 0, 100) < self->profile->generation_probability) {
        self->remaining = enemyGenerator_drawWeighted(self->weights, limit - self->livingCount) + 1;
        if (self->remaining)
            EnemyGenerator_generate(self, true);
    }
}

/*
 * Starts the automatic mode with a first lottery, if the timer stands still. If this lottery gives nothing, the timer stays
 * where it is and no enemy comes until the next call; later lotteries are repeated in each frame until one gives a group.
 */
void EnemyGenerator_boot(EnemyGenerator *self)
{
    if (self->profile && self->timer < 0) {
        EnemyGenerator_drawLot(self);
        self->mode = GENERATOR_AUTOMATIC;
    }
}

/* Called in each frame. */
void EnemyGenerator_update(EnemyGenerator *self)
{
    switch (self->mode) {
    case GENERATOR_ON_REQUEST:
        if (self->timer < 0 || self->waiting)
            return;
        if (--self->timer < 0 && self->remaining)
            EnemyGenerator_generate(self, false);
        break;
    case GENERATOR_AUTOMATIC:
        if (self->timer < 0 || --self->timer >= 0)
            return;
        self->timer = 0;
        if (self->remaining)
            EnemyGenerator_generate(self, false);
        else
            EnemyGenerator_drawLot(self);
        break;
    }
}

/* Stops at once; the rest of the group does not come. */
void EnemyGenerator_cancel(EnemyGenerator *self)
{
    self->remaining = 0;
    self->timer = -1;
    self->waiting = true;
}

/* How many enemies may still be added until there are enemy_max. */
s32 EnemyGenerator_countFree(EnemyGenerator *self)
{
    s32 count = 0;
    if (self->profile)
        count = self->profile->enemy_max - self->livingCount;
    return count;
}

/*
 * The velocity with which something has to be thrown to come from one point to the other, in units per second. speed is its
 * horizontal part. The vertical one makes up for a gravity of 120, which is close to the 117.6 of ThrownEnemy.
 */
u128 enemyGenerator_getThrowVelocity(const Vector *from, const Vector *to, f32 speed)
{
    u128 end = *to;
    u128 start = *from;
    u128 flatEnd = withY(end, 0);
    u128 flatStart = withY(start, 0);
    Floats way = subtract((Floats)flatEnd, (Floats)flatStart);
    f32 height = getY(end) - getY(start);
    f32 one = 1.0f;
    f32 time = length(way) / speed;
    Floats velocity = scale(way, one / time);
    return withY((u128)velocity, (height - time * time * -60.0f) / time);
}

}

/* ---- The thrown enemy ---- */

/* matching device: the two constructors are too long for the compiler to inline all of this by itself. */
#define INLINE static inline __attribute__((always_inline))

/* (0, 1, 0, 1) */
INLINE Floats upVector()
{
    Floats v;
    v = __builtin_mips5900_vsub(13, vuUnitW, vuUnitW, v);
    return __builtin_mips5900_vaddbc(2, vuUnitW, vuUnitW, 8, v);
}

/* called: the second copy of the constructor calls the function that makes a vector, the first one has it inside. */
template <bool called>
INLINE u128 makeScale(f32 factor)
{
    return called ? simd_Vector_make(factor, factor, factor, 0.0f) : makeVector(factor, factor, factor, 0.0f);
}

INLINE Floats randomDirection()
{
    u128 direction = randomDirectionInSpace();
    return (Floats)direction;
}

/* matching device: one function for each direction. As a parameter the direction would be copied. */
#define TURN_BY(m, direction) \
    Floats sum, result; \
    sum = __builtin_mips5900_vmulbc(15, m.axis[0], direction, 1, sum); \
    sum = __builtin_mips5900_vmaddbc(15, sum, m.axis[1], direction, 2, sum); \
    result = __builtin_mips5900_vmaddbc(15, sum, m.axis[2], direction, 4, result); \
    return result

/* Where (0, 1, 0) points after the turn of a matrix. */
INLINE Floats upOf(const NavMatrix &m)
{
    Floats v;
    v = __builtin_mips5900_vsub(13, vuUnitW, vuUnitW, v);
    v = __builtin_mips5900_vaddbc(2, vuUnitW, vuUnitW, 8, v);
    TURN_BY(m, v);
}

/* Where (0, 0, 1) points after the turn of a matrix. */
INLINE Floats forwardOf(const NavMatrix &m)
{
    Floats v;
    v = __builtin_mips5900_vsub(11, vuUnitW, vuUnitW, v);
    v = __builtin_mips5900_vaddbc(4, vuUnitW, vuUnitW, 8, v);
    TURN_BY(m, v);
}

/* matching device: matrices whose rows stay in the registers of the vector unit while they are copied: all of them, or only
 * the position. */
struct RowMatrix : NavMatrix {
    RowMatrix() {}
    RowMatrix(const RowMatrix &m)
    {
        axis[0] = (const Floats &)m.axis[0];
        axis[1] = (const Floats &)m.axis[1];
        axis[2] = (const Floats &)m.axis[2];
        position = (const Floats &)m.position;
    }
};

struct TranslationMatrix : NavMatrix {
    TranslationMatrix() {}
    TranslationMatrix(const TranslationMatrix &m) { *this = m; }
    TranslationMatrix &operator=(const TranslationMatrix &m)
    {
        axis[0] = m.axis[0];
        axis[1] = m.axis[1];
        axis[2] = m.axis[2];
        position = (const Floats &)m.position;
        return *this;
    }
};

template <bool called>
INLINE RowMatrix scaleMatrix(f32 factor)
{
    RowMatrix m;
    Matrix_construct(&m);
    u128 factors = makeScale<called>(factor);
    /* matching device: hides from the compiler where the factors come from, so that all rows are made of one copy. */
    asm("" : "+r"(factors));
    Floats v = (Floats)factors;
    m.axis[0] = __builtin_mips5900_vsub(14, v, v, v);
    m.axis[1] = __builtin_mips5900_vsub(13, v, v, v);
    m.axis[2] = __builtin_mips5900_vsub(11, v, v, v);
    m.position = vuUnitW;
    return RowMatrix(m);
}

INLINE TranslationMatrix translationMatrix(u128 position)
{
    TranslationMatrix m;
    Matrix_construct(&m);
    Floats w;
    w = __builtin_mips5900_vmove(7, (Floats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Pair zero = (Pair)(__int128_t)0;
    Pair one = __builtin_mips5900_pcpyud(zero, (Pair)__builtin_mips5900_prot3w((Words)vuUnitW));
    Pair y = __builtin_mips5900_pcpyud(one, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.position = w;
    m.axis[0] = (u128)x;
    m.axis[1] = (u128)y;
    m.axis[2] = (u128)z;
    return TranslationMatrix(m);
}

INLINE NavMatrix rotationOf(u128 quaternion)
{
    NavMatrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, quaternion);
}

/* The rotation about an axis. The axis should have the length 1. */
INLINE NavMatrix rotationAbout(const Floats &axis, f32 radians)
{
    NavMatrix m;
    Matrix_construct(&m);
    f32 half = radians * 0.5f;
    Floats xyz;
    xyz = __builtin_mips5900_vmulf(15, axis, fastSin(half), xyz);
    m = rotationOf(simd_withW((u128)xyz, fastCos(half)));
    return NavMatrix(m);
}

INLINE NavMatrix randomRotation()
{
    Vector axis;
    axis = withW(normalized(randomDirection()), 1.0f);
    return rotationAbout(axis, Random_float(gameRandom, -3.1415927f, 3.1415927f));
}

INLINE NavMatrix multiply(const RowMatrix &left, const NavMatrix &right)
{
    NavMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &left, &right);
    return product;
}

/* matching device: a function of its own, so that the name is copied from memory. */
INLINE const Octaword &trailName()
{
    static const union { char text[32]; Octaword name; } constant = {"fx_zak_ComBirth1_m"};
    return constant.name;
}

/*
 * Throws an enemy: puts the ball to the place in a random position and lets it fly and roll forward, 8 turns in a second.
 * Then it creates the model and the effect that follows it.
 */
template <bool called>
INLINE void construct(ThrownEnemy *self, Scene *scene, const Vector &position, const Vector &velocity,
                      const Octaword &enemyType, const Octaword &modelName, Entity *producer, f32 radius, f32 enemyScale)
{
    *(const void ***)self = ThrownEnemy_vtable;
    SoftBall_construct(&self->ball);
    self->enemyType = enemyType;
    NavWalker_constructEmpty(&self->walker);
    self->listener = 0;
    self->radius = radius;
    self->enemyScale = enemyScale;
    self->landingHeight = 0;        /* the producer may change it afterwards */
    self->scene = scene;
    self->producer = producer;
    self->trail.index = -1;
    self->trail.serial = -1;

    NavMatrix place = multiply(scaleMatrix<called>(radius), randomRotation());
    place.position = withW(position, 1.0f);
    SoftBall_place(&self->ball, &place);

    SoftBall_setSpin_ref(&self->ball, rotationAbout(normalized(cross(velocity, upVector())), game_pictureTime * -50.265484f));
    Floats step = scale(velocity, game_pictureTime);
    SoftBall_addVelocity_u128(&self->ball, (u128)step);
    (TranslationMatrix &)place = translationMatrix(position);
    self->model = Scene_createModel(scene, &modelName, &place, 0);
    self->lost = false;
    self->airFrames = 0;
    self->contacts = 0;
    self->restFrames = 0;
    self->resting = false;
    self->aboveMesh = false;
    EffectReference effect;
    Octaword name, constant;
    /* matching device: the name is written after the fields of the object. */
    asm("" : "=m"(name), "=m"(constant) : "m"(*self));
    constant = trailName();
    /* matching device: a second copy of the name. */
    name = constant;
    effects_playWithMatrix(&effect, &name, &place);
    self->trail = effect;
}

extern "C" {

void ThrownEnemy_construct_base(ThrownEnemy *self, Scene *scene, const Vector &position, const Vector &velocity,
                                const Octaword &enemyType, const Octaword &modelName, Entity *producer, f32 radius,
                                f32 enemyScale)
{
    construct<false>(self, scene, position, velocity, enemyType, modelName, producer, radius, enemyScale);
}

void ThrownEnemy_construct(ThrownEnemy *self, Scene *scene, const Vector &position, const Vector &velocity,
                           const Octaword &enemyType, const Octaword &modelName, Entity *producer, f32 radius,
                           f32 enemyScale)
{
    construct<true>(self, scene, position, velocity, enemyType, modelName, producer, radius, enemyScale);
}

}

ThrownEnemy::~ThrownEnemy() throw()
{
    Scene_deleteModel(scene, model);
}

extern "C" {

/* Its place and rotation as the ball has them. */
static inline NavMatrix placeOf(ThrownEnemy *self)
{
    NavMatrix m;
    Matrix_construct(&m);
    SoftBall_getMatrix(&self->ball, &m);
    return m;
}

/* The middle of the ball. The producer creates the enemy there. */
u128 ThrownEnemy_getPosition(ThrownEnemy *self)
{
    return placeOf(self).position;
}

/* The horizontal direction, with the length 1, in which it looks at the moment. The enemy that it becomes looks there, too. */
u128 ThrownEnemy_getDirection(ThrownEnemy *self)
{
    NavMatrix place = placeOf(self);
    Floats forward = forwardOf(place);
    u128 flat = withY((u128)forward, 0.0f);
    Floats direction = normalized((Floats)flat);
    return (u128)direction;
}

/* Gives its model another texture. A thrown zak_sky_sht is the head of a zak_gnd_nrm with two
 * other textures. */
u8 ThrownEnemy_replaceTexture(ThrownEnemy *self, const Octaword *texture, const Octaword *replacement)
{
    return Model_replaceTexture(self->model, texture, replacement);
}

/* Gives the model the place and rotation of the ball. */
void ThrownEnemy_preDraw(ThrownEnemy *self)
{
    NavMatrix place = placeOf(self);
    Model_setMatrix(self->model, &place);
}

/* Only the shadow, a round one that reaches 20 down: the scene draws the model. */
void ThrownEnemy_draw(ThrownEnemy *self)
{
    shadow_addBelow(self->model->place.position, 0, self->radius, 20.0f);
}

/* Moves the ball sideways to where the triangles allow it to be. */
static inline void keepAboveMesh(ThrownEnemy *self, const NavMatrix &place)
{
    u128 allowed = NavWalker_move_u128(&self->walker, &place.position);
    u128 position = place.position;
    u128 target = withY(allowed, getY(position));
    Floats offset = subtract((Floats)target, (Floats)position);
    SoftBall_shift_u128(&self->ball, (u128)offset);
}

/*
 * Called in each frame.
 *
 * Without landingHeight the ball bounces and rolls until the same points have touched the ground for a third of a second.
 * With landingHeight it does not collide with anything: a line down from its middle tells when the ground is near enough.
 * Both ways it counts as landed only above the triangles on which enemies walk. Once it is there, it does not leave them any
 * more and turns itself upright. The listener may delete the object, so it is told last.
 */
void ThrownEnemy_update(ThrownEnemy *self)
{
    /* The velocities are units per frame, so at 60 frames per second this is a gravity of 117.6. */
    f32 fall = game_pictureTime * 1.96f;
    SoftBall *ball = &self->ball;
    SoftBall next = *ball;
    SoftBall_addVelocity_u128(&next, makeVector(0, -fall, 0, 1));
    SoftBall_move(&next);
    for (s32 i = 0; i < 10; i++)
        SoftBall_keepShape(&next, 0.04f);

    bool nearGround = false;
    NavMatrix place;
    if (self->landingHeight == 0.0f) {
        s32 contacts = SoftBall_collide_s32(&next, ball, 1, self->producer, 0);
        if (!self->resting && contacts && contacts == self->contacts) {
            if (++self->restFrames > game_pictureRate * 0.33333331f) {
                if (self->aboveMesh) {
                    Matrix_construct(&place);
                    SoftBall_getMatrix(&self->ball, &place);
                    keepAboveMesh(self, place);
                }
                self->resting = true;
                if (self->aboveMesh && self->listener)
                    self->listener->onLanded(self);
                return;
            }
        } else {
            self->restFrames = 0;
        }
        self->contacts = contacts;
        if (!contacts) {
            if (++self->airFrames > game_pictureRate)
                self->lost = true;
        } else {
            self->airFrames = 0;
        }
    } else {
        LineHit hit;
        Floats down = scale(upVector(), self->landingHeight);
        Matrix_construct(&place);
        SoftBall_getMatrix(&self->ball, &place);
        LineHit_construct(&hit, place.position, __builtin_mips5900_vsub(15, place.position, down, down), 0, 0, 0);
        nearGround = hit.found;
    }
    SoftBall_follow(&self->ball, &next);
    Matrix_construct(&place);
    SoftBall_getMatrix(&self->ball, &place);
    if ((!self->aboveMesh && self->contacts) || nearGround) {
        NavTriangle *triangle = NavGraph_findTriangle(navGraph_enemies, place.position);
        if (triangle) {
            NavWalker_start(&self->walker, triangle, &place.position, self->radius);
            self->aboveMesh = true;
        }
    }
    if (self->aboveMesh)
        keepAboveMesh(self, place);
    enemyGenerator_moveEffect(&self->trail, &place, 3);
    if (self->aboveMesh) {
        Floats up = normalized(upOf(place));
        if (dot(up, upVector()) < 0.95f) {      /* it leans more than 18 degrees */
            /* matching device: upVector() written out. */
            Floats vertical;
            vertical = __builtin_mips5900_vsub(13, vuUnitW, vuUnitW, vertical);
            vertical = __builtin_mips5900_vaddbc(2, vuUnitW, vuUnitW, 8, vertical);
            Floats axis = cross(up, vertical);
            NavMatrix turn = rotationAbout(axis, game_pictureTime * 0.62831855f);
            SoftBall_addSpin(&self->ball, &turn);
        }
    }
    if (nearGround && self->aboveMesh && self->listener)
        self->listener->onLanded(self);
}

}
