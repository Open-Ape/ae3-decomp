/*
 * What all bosses share, part 6: the antenna of the boss that explodes after a fight (boss::Antenna), and what the compiler
 * made of templates, global objects and inline functions of the whole file.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"
#include "m2c_ee_packed.h"
#include "mmi.h"

/* The motion of the antenna, for the constructor of its model. */
struct AntennaMotion {
    const char *name;
    const char *motion;
    s32 unknown_08;
    u8 unknown_0C;
};

/* The part "MessagePipe" of an entity takes texts. */
struct MessagePipe;

struct PipeOwner {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual MessagePipe *query(u128 part);  /* 0x08 */
};

/* A named point of the stage. */
struct StagePoint {
    u8 pad00[0x20];
    u128 position;                          /* 0x20 */
    u8 pad30[0x10];
    u128 scale;                             /* 0x40 */
};

struct PointMatrix {
    VuFloats row[4];
};

/* An effect with its table of virtual functions, for the destructor of an array of them. */
struct EffectObject {
    virtual void start();
    virtual void stop();
    virtual void unknown_08();
    virtual void unknown_0C();
    virtual ~EffectObject() throw();
    u8 pad04[0xE0 - 0x04];
};

/* A name whose halves can be read in two ways.
 * matching device: the array view makes the second load wait for the first store when the name is copied; the field view
 * lets them pass each other. */
struct NameHalves {
    union {
        VuDoublewords half[2];
        struct {
            VuDoublewords lo, hi;
        };
    };
    NameHalves() {}
    NameHalves(const NameHalves &other) { lo = other.lo; hi = other.hi; }
};

/* What the game knows about an area. */
struct AreaInfo {
    u8 pad00[0x68];
    NameHalves *progress;                   /* 0x68: the value of stage_progress with which one comes here first */
};

/* matching device: a hit as plain quadwords, for the order in which it is copied. */
struct HitBits {
    u128 part[5];
};

/* The objects that a shape touches, as FoundObjects_constructAtPoint and the others find them. */
struct FoundTarget {
    Entity *entity;
    s32 shape;                              /* the number of the shape that was touched */
};

struct FoundTargets {
    FoundTarget *entries;
    s32 count;
    u8 found;
};

extern "C" {
extern void *stagePlaceholders;                    /* the points of the stage */
extern u8 gameRandom[];                     /* the random numbers */
extern u8 boss_Antenna_skipped;
extern boss_FlagEvent boss_flagEvent;
extern AntennaMotion boss_Antenna_motions;
extern const char *boss_Antenna_stateNames[]; /* the Japanese for "preparing" */
extern boss_Sound boss_silentSound;
extern const void *Entity_vtable[], *ModelEvent_vtable[], *boss_Part_vtable[];
extern const void *EnemyJumpMoveEntity_vtable[], *boss_Antenna_vtable[];
extern const u128 D_006B9D10;               /* "MessagePipe" */
extern const NameHalves D_006B9C60, D_006B9C80, D_006B9CA0; /* "boss", "boss4", "boss6" */
extern const NameHalves D_006B9CC0;         /* "stage_progress" */

simd::Octaword Octaword_fromText(const char *text);
/* matching device: the same function with the place of its result spelled out. */
void Octaword_fromText__into(simd::Octaword *out, const char *text) asm("Octaword_fromText");
s32 sprintf(char *, const char *, ...);
void *_Znwj(u32);
void _ZdlPv(void *) throw();
s32 isPlayer(void *entity);
s32 Random_int(void *random, s32 low, s32 high); /* a number from low to high - 1 */
f32 fastAtan(f32 x);                   /* arc tangent */
u128 randomDirectionInSpace(void);                   /* a random direction, length 1 */

const char *stage_getAreaName(void);            /* the name of the stage */
void stageCommand_clearStage(s32 direct);             /* the requests clearStage and clearStageDirect */
void *getGameValues(void);                  /* the values that the game keeps by name */
/* matching device: the result is written to out. */
void Variables_getText(NameHalves *out, void *values, NameHalves *name); /* the value of a name */
AreaInfo *findArea(NameHalves *stage); /* or 0 */
s32 simd_matchesPattern(VuDoublewords subject, VuDoublewords pattern); /* whether pattern is the beginning of subject */

PipeOwner *entities_find(const simd::Octaword *name); /* any entity by its name, or 0 */
void MessagePipe_sendText(MessagePipe *pipe, const char *message); /* sends a text to an entity */
StagePoint *PlaceholderTable_find(void *points, const simd::Octaword *name); /* a point by its name */
/* matching device: the result is written to out. */
void Placeholder_getMatrix(PointMatrix *out, StagePoint *point); /* its place */
void boss_Puppet_construct(PuppetModel *model, Entity *owner, const simd::Octaword *file, const AntennaMotion *motions, s32 count); /* the constructor */
void Puppet_addShapes(PuppetModel *model, const simd::Octaword *name); /* the lights of the point (probably) */
void Puppet_addCollision(PuppetModel *model, const simd::Octaword *name); /* as above, for something else of the model */
void boss_createCameraAntenna(void);                   /* creates and shows the camera "antenna", which looks from antenna_cam to antenna_ref */
void screenFade_fromBlack(f32 seconds);            /* the picture appears */
void screenFade_toBlack(f32 seconds);            /* the picture goes dark */

/* effects and sounds (file "lists") */
void boss_Effect_construct(boss_Effect *self);      /* the constructor */
void boss_Effect_destruct(boss_Effect *self) throw(); /* the destructor */
void boss_Effect_init(boss_Effect *self, void *owner, const char *effect, s32 unknown, s32 count); /* names the effect and its owner */
void boss_Attachment_setNode(boss_Effect *self, const char *point); /* the point of the model at which it is */
void boss_Attachment_setStopsWithIt(boss_Effect *self, s32 value); /* endsWithObject */
void boss_Attachment_start(void *self);             /* starts an effect or a sound now */
void boss_Attachment_startAfter(void *self, f32 seconds); /* starts an effect or a sound later */
void boss_Sound_construct(boss_Sound *self);       /* the constructor */
void boss_Sound_destruct(boss_Sound *self) throw(); /* the destructor */
void boss_Sound_init(boss_Sound *self, void *owner, const char *sound, s32 unknown); /* names the sound and its owner */

void EntityHandle_destruct(void *self);
void boss_DemoEvent_construct(boss_DemoEvent *self);
void boss_FlagEvent_construct(boss_FlagEvent *self);
void boss_FlagEvent_destruct(boss_FlagEvent *self);
void boss_Antenna_createEffects(boss_Antenna *self);
void boss_Antenna_runStep(boss_Antenna *self);
}


/* Whether every byte of the pattern that is not 0 is equal in the subject. */
static inline bool matchesHalf(VuDoublewords subject, VuDoublewords pattern)
{
    typedef short VuHalves __attribute__((vector_size(16)));
    VuDoublewords value = subject;
    u128 mask;
    /* matching device: byte masks and compares as single instructions. */
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(pattern));
    asm("pceqb %0,%1,$0" : "=r"(mask) : "r"(mask));
    asm("pand %0,%0,%1" : "+r"(value) : "r"(mask));
    asm("pceqw %0,%1,%2" : "=r"(value) : "r"(value), "r"(pattern));
    VuHalves packed = __builtin_mips5900_ppach((VuHalves)(__int128_t)0, (VuHalves)value);
    /* matching device: reduce the packed result to a flag. */
    s32 differing;
    asm("not %0,%1" : "=r"(differing) : "r"(packed));
    s32 same;
    asm("sltiu %0,%1,1" : "=r"(same) : "r"(differing));
    return same;
}

/* Whether a name begins with the pattern. */
static inline bool matches(NameHalves &name, NameHalves pattern)
{
    bool result = false;
    if (matchesHalf(name.lo, pattern.lo))
        result = simd_matchesPattern(name.hi, pattern.hi) != 0;
    return result;
}

static inline bool equal(const NameHalves &a, const NameHalves &b)
{
    return EQ128((u128)a.lo, (u128)b.lo) && EQ128((u128)a.hi, (u128)b.hi);
}

static inline bool differ(const NameHalves &a, const NameHalves &b)
{
    return !equal(a, b);
}

extern "C" {

/* When a boss is beaten for the first time: makes the exploding antenna and returns the event of its demo. 0 in stages
 * without an antenna (boss4 and boss6) and when the story is further than this stage. */
s32 boss_createAntenna(void)
{
    NameHalves *stage = (NameHalves *)stage_getAreaName();
    NameHalves name;
    name.half[0] = stage->half[0];
    name.half[1] = stage->half[1];

    if (!matches(name, D_006B9C60))
        return 0;
    if (matches(name, D_006B9C80))
        return 0;
    if (matches(name, D_006B9CA0))
        return 0;

    NameHalves progress;
    void *values = getGameValues();
    NameHalves key(D_006B9CC0);
    Variables_getText(&progress, values, &key);
    if (differ(*findArea(&name)->progress, progress))
        return 0;

    boss_Antenna *antenna = (boss_Antenna *)::operator new(0x1760);
    boss_Antenna_construct(antenna);
    return (s32)antenna->event;
}

/* Nobody calls it. */
void boss_Antenna_create(void)
{
    boss_Antenna_construct((boss_Antenna *)_Znwj(0x1760));
}

/* Hits all targets. The result is 1 if one of them was the player and took the hit (onHit returned exactly 1). In the game
 * it is a template with one copy for each kind of shape. */
#define HIT_TARGETS(NAME) \
s32 NAME(FoundTargets targets, Entity *source, HitBits hit)                                                        \
{                                                                                                                  \
    s32 result = 0;                                                                                                \
    s32 i;                                                                                                         \
    if (targets.found) {                                                                                           \
        for (i = 0; i < targets.count; ++i) {                                                                      \
            Entity *entity = targets.entries[i].entity;                                                            \
            if ((entity->onHit(source, targets.entries[i].shape, (const Hit *)&hit) ^ 1) == 0 && isPlayer(entity)) \
                result = 1;                                                                                        \
        }                                                                                                          \
    }                                                                                                              \
    return result;                                                                                                 \
}

HIT_TARGETS(boss_PointTargets_hit)
HIT_TARGETS(boss_LineTargets_hit)
HIT_TARGETS(boss_SphereTargets_hit)
HIT_TARGETS(boss_CapsuleTargets_hit)

/* Constructs (or destroys) the global objects of the file; made by the compiler. */
void boss_common_initStatics(s32 construct, s32 priority)
{
    s32 other = priority ^ 0xFFFF;
    if ((other | (construct ^ 1)) == 0) {
        boss_FlagEvent_construct(&boss_flagEvent);
        boss_Antenna_motions.name = "Taiki";
        boss_Antenna_motions.unknown_08 = 0;
        boss_Antenna_motions.motion = "bs_antenna_bakuha_o";
        boss_Antenna_motions.unknown_0C = 1;
    }
    if ((other | construct) == 0)
        boss_FlagEvent_destruct(&boss_flagEvent);
}

/* The angle of a level direction about Y, from -pi to pi: 0 along X, pi/2 along Z. */
f32 boss_getAngle(f32 x, f32 z)
{
    f32 angle;
    if (x == 0.0f) {
        angle = -1.57079632679f;
        if (!(z < 0.0f))
            angle = 1.57079632679f;
    } else {
        angle = fastAtan(z / x);
        if (x < 0.0f)
            angle += (z < 0.0f) ? -3.14159265359f : 3.14159265359f;
    }
    return angle;
}

void boss_destroySilentSound(void)
{
    boss_Sound_destruct(&boss_silentSound);
}

void boss_common_construct(void)
{
    boss_common_initStatics(1, 0xFFFF);
}

void boss_common_destruct(void)
{
    boss_common_initStatics(0, 0xFFFF);
}

/* ---- The inline functions of the file, which stand at another place of the executable ---- */

void boss_FlagEvent_destruct(boss_FlagEvent *self)
{
    self->vtable = ModelEvent_vtable;
}

void boss_FlagEvent_delete(boss_FlagEvent *self)
{
    self->vtable = ModelEvent_vtable;
    _ZdlPv(self);
}

void EnemyJumpMoveEntity_destruct(EnemyJumpMoveEntity *self)
{
    *(const void ***)self = EnemyJumpMoveEntity_vtable;
    EntityHandle_destruct(self->owner);
    *(const void ***)self = Entity_vtable;
}

void EnemyJumpMoveEntity_delete(EnemyJumpMoveEntity *self)
{
    *(const void ***)self = EnemyJumpMoveEntity_vtable;
    EntityHandle_destruct(self->owner);
    *(const void ***)self = Entity_vtable;
    _ZdlPv(self);
}

void boss_DemoEvent_destruct(boss_DemoEvent *self)
{
    self->vtable = ModelEvent_vtable;
}

void boss_DemoEvent_delete(boss_DemoEvent *self)
{
    self->vtable = ModelEvent_vtable;
    _ZdlPv(self);
}

void boss_Util_MotionCamera_destruct(boss_Util_MotionCamera *self)
{
    *(const void ***)self = Entity_vtable;
}

void boss_Util_MotionCamera_delete(boss_Util_MotionCamera *self)
{
    *(const void ***)self = Entity_vtable;
    _ZdlPv(self);
}

void boss_FloatSlide_destruct(boss_FloatSlide *self)
{
    self->vtable = boss_Part_vtable;
}

void boss_FloatSlide_delete(boss_FloatSlide *self)
{
    self->vtable = boss_Part_vtable;
    _ZdlPv(self);
}

void boss_VectorSlide_destruct(boss_VectorSlide *self)
{
    self->vtable = boss_Part_vtable;
}

void boss_VectorSlide_delete(boss_VectorSlide *self)
{
    self->vtable = boss_Part_vtable;
    _ZdlPv(self);
}

void boss_Push_destruct(boss_Push *self)
{
    self->vtable = boss_Part_vtable;
}

void boss_Push_delete(boss_Push *self)
{
    self->vtable = boss_Part_vtable;
    _ZdlPv(self);
}

void boss_HitReaction_destruct(boss_HitReaction *self)
{
    self->vtable = boss_Part_vtable;
}

void boss_HitReaction_delete(boss_HitReaction *self)
{
    self->vtable = boss_Part_vtable;
    _ZdlPv(self);
}

/* The matrix of the game from its four rows. The loop is what is left of the empty constructors of the rows. */
void boss_Matrix_construct(WorldMatrix *self, u128 x, u128 y, u128 z, u128 w)
{
    s32 i = 3;
    while (i--) {
    }
    self->row[0].q = x;
    self->row[1].q = y;
    self->row[2].q = z;
    self->row[3].q = w;
}

/* Remembers the energy of this frame for the next one. */
void boss_Energy_update(boss_Energy *self)
{
    self->before = self->energy;
}

/* Tells an entity of the stage to hide. */
static inline void hide(PipeOwner *entity)
{
    if (entity != 0)
        MessagePipe_sendText(entity->query(D_006B9D10), "disp_off");
}

/* Hides the antenna of the stage and puts a model that can explode at its place, with 22 effects and 4 sounds. The model
 * is bs_antenna_bos1, bs_antenna_bos2, ... after the number of the stage. */
void boss_Antenna_construct(boss_Antenna *self)
{
    struct {
        simd::Octaword name;
        PointMatrix matrix;
        char text[16];
    } frame;

    /* matching device: form the first pair of zeros in t7. */
    register s32 zero asm("t7") = 0;
    s128 pair = m2c_ee_ppacw_bits(zero, zero);
    /* matching device: complete the pair before the call. */
    asm("" : "+r"(pair) : : "memory");

    s32 left = 4;
    Octaword_fromText__into(&frame.name, "Antenna");
    boss_Effect *burst = self->burst;
    boss_bossBase_construct_base(self, (const Name *)&frame.name, m2c_ee_ppacw_bits(pair, pair), ENTITY_SYSTEM);
    *(const void ***)self = boss_Antenna_vtable;
    boss_Effect_construct(&self->explosion[0]);
    boss_Effect_construct(&self->explosion[1]);
    boss_Effect_construct(&self->explosion[2]);
    boss_Effect_construct(&self->explosion[3]);
    boss_Effect_construct(&self->explosion[4]);
    boss_Effect_construct(&self->smoke[0]);
    boss_Effect_construct(&self->smoke[1]);
    boss_Effect_construct(&self->smoke[2]);
    boss_Effect_construct(&self->smoke[3]);
    boss_Effect_construct(&self->smoke[4]);
    boss_Effect_construct(&self->smoke[5]);
    boss_Effect_construct(&self->smoke[6]);
    boss_Effect_construct(&self->smoke[7]);
    boss_Effect_construct(&self->smoke[8]);
    boss_Effect_construct(&self->smoke[9]);
    boss_Effect_construct(&self->smoke[10]);
    boss_Effect_construct(&self->smoke[11]);
    do {
        left--;
        boss_Effect_construct(burst);
        burst++;
    } while (left != -1);
    boss_Effect_construct(&self->unused);
    boss_Sound_construct(&self->sound[0]);
    boss_Sound_construct(&self->sound[1]);
    boss_Sound_construct(&self->sound[2]);
    boss_Sound_construct(&self->sound[3]);
    boss_Antenna_createEffects(self);

    Octaword_fromText__into(&frame.name, "bs_antenna");
    hide(entities_find(&frame.name));
    Octaword_fromText__into(&frame.name, "bs_antenna_biri");
    hide(entities_find(&frame.name));

    void *points = stagePlaceholders;
    Octaword_fromText__into(&frame.name, "bs_antenna");
    StagePoint *point = PlaceholderTable_find(points, &frame.name);
    (u128 &)self->origin = point->position;
    Placeholder_getMatrix(&frame.matrix, point);
    VuFloats forward = (VuFloats)m2c_ee_ppacw_bits(m2c_ee_ppacw_bits(0, 0x3F800000), m2c_ee_ppacw_bits(0, 0));
    VuFloats row = frame.matrix.row[0];
    VuFloats sum = __builtin_mips5900_vmulbc(15, row, forward, 1, row);
    sum = __builtin_mips5900_vmaddbc(15, sum, frame.matrix.row[1], forward, 2, frame.matrix.row[1]);
    sum = __builtin_mips5900_vmaddbc(15, sum, frame.matrix.row[2], forward, 4, frame.matrix.row[2]);
    sum = __builtin_mips5900_vmaddbc(15, sum, frame.matrix.row[3], forward, 8, frame.matrix.row[3]);
    (u128 &)self->direction = bits(sum);
    (u128 &)self->scale = point->scale;

    sprintf(frame.text, "bs_antenna_bos%d", stage_getAreaName()[4] - '0');
    PuppetModel *model = (PuppetModel *)_Znwj(0x1F0);
    Octaword_fromText__into(&frame.name, frame.text);
    boss_Puppet_construct(model, self, &frame.name, &boss_Antenna_motions, 1);
    self->model = model;
    Octaword_fromText__into(&frame.name, "bs_antenna");
    Puppet_addShapes(self->model, &frame.name);
    Octaword_fromText__into(&frame.name, "bs_antenna");
    Puppet_addCollision(self->model, &frame.name);

    boss_createCameraAntenna();
    boss_DemoEvent *event = (boss_DemoEvent *)_Znwj(0x60);
    boss_DemoEvent_construct(event);
    self->event = event;
    boss_DemoEvent_reset(event);
    screenFade_fromBlack(0.3f);
    self->soundCount = 0;
    self->burstLimit = 0;
    self->burstCount = 0;
    /* matching device: keep this store last. */
    asm volatile("" : : : "memory");
    self->soundLimit = 0;
}

/* Names an effect and its point and lets it start after some seconds.
 * matching device: a macro, because an inline function moves the addresses of the effects. */
#define ATTACH(self, target, name, point, seconds) \
    boss_Effect_init(&(target), self, name, 8, 8); \
    boss_Attachment_setNode(&(target), point); \
    boss_Attachment_setStopsWithIt(&(target), 1); \
    boss_Attachment_startAfter(&(target), seconds)

/* The explosions follow one another from 1.7 to 4.3 seconds, the smoke from 4 to 4.6 seconds. The small bursts are started
 * by doUpdate. */
void boss_Antenna_createEffects(boss_Antenna *self)
{
    for (s32 i = 0; i < 5; i++) {
        char point[32];
        boss_Effect &burst = self->burst[i];
        boss_Effect_init(&burst, self, "fx_zak_ComExp1_m", 8, 8);
        sprintf(point, "mark_explo_%c", (char)('a' + i));
        boss_Attachment_setNode(&burst, point);
        boss_Attachment_setStopsWithIt(&burst, 1);
        self->burst[i].usesMatrix = true;
    }
    /* matching device: name both effects here, so that each address is formed once before the calls. */
    const char *explosion = "fx_cdmo_antenna_exp";
    const char *smoke = "fx_zak_ComSmkB";
    ATTACH(self, self->explosion[0], explosion, "mark_explo_a", 1.66666651f);
    ATTACH(self, self->explosion[1], explosion, "mark_explo_b", 1.83333313f);
    ATTACH(self, self->explosion[2], explosion, "mark_explo_c", 1.66666651f);
    ATTACH(self, self->explosion[3], explosion, "mark_explo_d", 4.3333330f);
    ATTACH(self, self->explosion[4], explosion, "mark_explo_e", 3.66666627f);
    ATTACH(self, self->smoke[0], smoke, "mark_smoke_a1", 3.99999976f);
    ATTACH(self, self->smoke[1], smoke, "mark_smoke_a2", 3.99999976f);
    ATTACH(self, self->smoke[2], smoke, "mark_smoke_a3", 3.99999976f);
    ATTACH(self, self->smoke[3], smoke, "mark_smoke_a4", 3.99999976f);
    ATTACH(self, self->smoke[4], smoke, "mark_smoke_b1", 4.56666613f);
    ATTACH(self, self->smoke[5], smoke, "mark_smoke_b2", 4.56666613f);
    ATTACH(self, self->smoke[6], smoke, "mark_smoke_b3", 4.56666613f);
    ATTACH(self, self->smoke[7], smoke, "mark_smoke_b4", 4.56666613f);
    ATTACH(self, self->smoke[8], smoke, "mark_smoke_c1", 4.3333330f);
    ATTACH(self, self->smoke[9], smoke, "mark_smoke_c2", 4.3333330f);
    ATTACH(self, self->smoke[10], smoke, "mark_smoke_c3", 4.3333330f);
    ATTACH(self, self->smoke[11], smoke, "mark_smoke_c4", 4.3333330f);

    boss_Sound_init(&self->sound[0], self, "COM2_Saru_Missile_Explosion", 0);
    boss_Sound_init(&self->sound[1], self, "COM3_Explosion", 0);
    boss_Sound_init(&self->sound[2], self, "COM2_Saru_Bomb_Explosion", 0);
    boss_Sound_init(&self->sound[3], self, "ZAKO_Explosion2", 0);
    self->sound[0].unknown_79 = false;
    self->sound[1].unknown_79 = false;
    self->sound[2].unknown_79 = false;
    self->sound[3].unknown_79 = false;
    boss_Attachment_startAfter(&self->sound[0], 1.66666651f);
    boss_Attachment_startAfter(&self->sound[1], 1.99999988f);
    boss_Attachment_startAfter(&self->sound[2], 3.66666627f);
}

/* It has only the state 0. */
const char *boss_Antenna_getStateName(boss_Antenna *, s32 state)
{
    if (state <= 0)
        return boss_Antenna_stateNames[state];
    return 0;
}

static inline __attribute__((always_inline)) void destroyAntenna(boss_Antenna *self)
{
    *(const void ***)self = boss_Antenna_vtable;
    boss_Sound_destruct(&self->sound[3]);
    boss_Sound_destruct(&self->sound[2]);
    boss_Sound_destruct(&self->sound[1]);
    boss_Sound_destruct(&self->sound[0]);
    boss_Effect_destruct(&self->unused);
    if (((EffectObject *)&self->burst[0]) != 0) {
        EffectObject *burst = ((EffectObject *)&self->burst[0]) + 5;
    next:
        if (((EffectObject *)&self->burst[0]) != burst) {
            burst--;
            burst->~EffectObject();
            goto next;
        }
    }

    boss_Effect_destruct(&self->smoke[11]);
    boss_Effect_destruct(&self->smoke[10]);
    boss_Effect_destruct(&self->smoke[9]);
    boss_Effect_destruct(&self->smoke[8]);
    boss_Effect_destruct(&self->smoke[7]);
    boss_Effect_destruct(&self->smoke[6]);
    boss_Effect_destruct(&self->smoke[5]);
    boss_Effect_destruct(&self->smoke[4]);
    boss_Effect_destruct(&self->smoke[3]);
    boss_Effect_destruct(&self->smoke[2]);
    boss_Effect_destruct(&self->smoke[1]);
    boss_Effect_destruct(&self->smoke[0]);
    boss_Effect_destruct(&self->explosion[4]);
    boss_Effect_destruct(&self->explosion[3]);
    boss_Effect_destruct(&self->explosion[2]);
    boss_Effect_destruct(&self->explosion[1]);
    boss_Effect_destruct(&self->explosion[0]);
    boss_bossBase_destruct_base(self);
}

void boss_Antenna_destruct(boss_Antenna *self)
{
    /* matching device: a reference keeps the last call from becoming a jump. */
    boss_Antenna *const &object = self;
    destroyAntenna(object);

}

void boss_Antenna_delete(boss_Antenna *self)
{
    destroyAntenna(self);
    _ZdlPv(self);
}

struct PlainMatrix {
    u128 x, y, z, w;
    PlainMatrix() {}
    PlainMatrix(const PlainMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline PlainMatrix plainTranslation(u128 position)
{
    PlainMatrix m;
    Matrix_construct(&m);
    VuFloats w;
    w = __builtin_mips5900_vmove(7, (VuFloats)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    VuDoublewords last = __builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW));
    u128 y = (u128)__builtin_mips5900_pcpyud(last, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((VuWords)y);
    u128 z = (u128)__builtin_mips5900_prot3w((VuWords)x);
    m.w = (u128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return PlainMatrix(m);
}

static inline u128 scaled(u128 v, f32 factor)
{
    VuFloats r;
    return (u128)__builtin_mips5900_vmulf(15, (VuFloats)v, factor, r);
}

static inline s32 randomBetween(s32 low, s32 high) { return Random_int(gameRandom, low, high); }

/* Hides an entity of the stage by its name. */
static inline void hideNamed(const char *text)
{
    simd::Octaword name = Octaword_fromText(text);
    hide(entities_find(&name));
}

/* matching device: self->burst[index] with the index added to the object first; a macro, because an inline function keeps
 * the sum in a register. */
#define BURST_AT(self, index) (((boss_Antenna *)((u8 *)(self) + (index) * sizeof(boss_Effect)))->burst[0])

/* Keeps the antenna of the stage hidden and starts small explosions 40 units away from the five points, and the last of
 * the four sounds: in the first 2.5 seconds an explosion every 2 or 3 frames and a sound every 11 to 20, later every 9 to 24
 * and every 21 to 40. */
void boss_Antenna_doUpdate(boss_Antenna *self)
{
    boss_Antenna_runStep(self);
    hideNamed("bs_antenna");
    hideNamed("bs_antenna_biri");
    if (++self->burstCount > self->burstLimit) {
        s32 index = randomBetween(0, 5);
        u128 offset = scaled(randomDirectionInSpace(), 40.0f);
        boss_Effect *burst = &self->burst[index];
        PlainMatrix place = plainTranslation(offset);
        if (!BURST_AT(self, index).matrix) {
            WorldMatrix *fresh = (WorldMatrix *)_Znwj(sizeof(WorldMatrix));
            Matrix_construct(fresh);
            BURST_AT(self, index).matrix = fresh;
        }
        *(PlainMatrix *)burst->matrix = place;

        boss_Attachment_start(burst);
        self->burstCount = 0;
        if (boss_bossBase_getTime(self, BOSS_STATE) < 2.5f)
            self->burstLimit = randomBetween(0, 2) + 1;
        else
            self->burstLimit = randomBetween(0, 16) + 8;
    }
    if (++self->soundCount > self->soundLimit) {
        boss_Attachment_start(&self->sound[3]);
        self->soundCount = 0;
        if (boss_bossBase_getTime(self, BOSS_STATE) < 2.5f)
            self->soundLimit = randomBetween(10, 20);
        else
            self->soundLimit = randomBetween(20, 40);
    }
}

/* The demo takes 7 seconds; the skip button ends it. The picture goes dark for 0.4 seconds, then the stage is cleared. */
void boss_Antenna_runStep(boss_Antenna *self)
{
    if (boss_isSkipPressed() != 0 && self->step != 2 && boss_Antenna_skipped == 0) {
        boss_bossBase_setStep(self, 1);
        boss_Antenna_skipped = 1;
    } else {
        switch (self->activeStep()) {
        case 0:     /* the explosion */
            boss_Antenna_skipped = 0;
            boss_bossBase_advance(self, BOSS_STEP);
            self->stepDelay = 7.0f;
            return;
        case 2:     /* the end */
            boss_DemoEvent_end(self->event);
            stageCommand_clearStage(0);
            return;
        case 1: {   /* the picture goes dark */
            f32 seconds = 0.4f;
            boss_bossBase_advance(self, BOSS_STEP);
            screenFade_toBlack(seconds);
            self->stepDelay = seconds;
            break;
        }
        }
    }
}

}
