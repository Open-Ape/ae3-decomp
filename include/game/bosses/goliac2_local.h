#ifndef GAME_BOSSES_GOLIAC2_LOCAL_H
#define GAME_BOSSES_GOLIAC2_LOCAL_H

/*
 * What goliac2.cpp needs: the functions of other files that it calls, and small helpers for vectors, names and
 * matrices. The functions declared at the start belong to other files; the comments say what they do.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/goliac2.h"
#include "m2c_ee_packed.h"

typedef VuWords Words;
typedef VuDoublewords Doublewords;

/* What FoundObjects_constructInSphere and FoundObjects_constructOnLine find near a point or along a line. */
struct FoundShape {
    Entity *object;
    s32 shape;
};
struct FoundShapes;
extern "C" void EntityHitList_destruct(FoundShapes *self);   /* its destructor */
struct FoundShapes {
    FoundShape *entries;
    s32 count;
    s32 pad[2];
    ~FoundShapes() { EntityHitList_destruct(this); }
};

extern "C" {
u128 randomDirectionInSpace();                   /* a random direction */
f32 fastSin(f32 radians);
f32 fastCos(f32 radians);

/* tables */
s32 configPool_findTable(const char *file, s32 type); /* opens a table */

/* the player and other objects */
s32 isPlayer(Entity *entity);
u128 boss_getPlayerPosition();                   /* the place of the player */
s32 boss_isSkipPressed();                    /* the button that ends a demo was pressed */
void boss_placePlayer(const WorldMatrix *place, s32 release); /* puts the player somewhere */
s32 boss_getHero();                    /* who the player is: 0 Satoru, 1 Sayaka */
const char *boss_getHeroVehicle();            /* the object of the scene for this player */
void stageCommand_changeArea(const Octaword &stage, const Octaword &start); /* goes on to another stage */
/* directions */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w); /* the four numbers as a vector */
f32 simd_Vector_get(u128 v, s32 lane);    /* one number of v */
u128 simd_Vector_with(u128 v, s32 lane, f32 number); /* v with one number changed */

/* camera and picture */
void boss_switchCamera(const char *camera, f32 seconds); /* changes to a camera of the stage */
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *self); /* removes it */
void screenFade_fromBlack(f32 seconds);        /* the picture appears */
void cameras_shake(f32 height, f32 swings, f32 seconds, f32 unknown); /* shakes the picture */

/* events and streams */
void stageCommand_beginModelEvent(boss_DemoEvent *event); /* the game waits for this event */
void boss_DemoEvent_end(boss_DemoEvent *self);  /* ends it */
void boss_Stream_play(boss_Stream *self, const char *file); /* begins to play it */

/* scenery and shapes */
SceneryModel *boss_bossBase_createScenery(boss_bossBase *self, const char *scene, const char *object); /* finds an object of a scene and shows it */
void boss_bossBase_removeScenery(boss_bossBase *self, SceneryModel *model); /* hides it again (probably) */
void Model_setMatrix(SceneryModel *model, const WorldMatrix &matrix); /* puts it there */
void *Model_getCollision(SceneryModel *model);
s32 ModelCollision_submit(void *part, Entity *owner);   /* the shapes of the part belong to this object (probably) */
void collision_addBox(s32 mask, u128 center, const void *rotation, u128 size, Entity *owner, s32 number); /* in this frame others can hit a box */
void FoundObjects_constructInSphere(FoundShapes *out, u128 center, f32 radius, Entity *finder, u8 mask); /* the shapes near a point */
void FoundObjects_constructOnLine(FoundShapes *out, u128 from, u128 to, Entity *finder, u8 mask); /* the shapes along a line */

/* models and motions */
void boss_Puppet_play(PuppetModel *model, const char *motion); /* plays a motion */
void boss_Puppet_update(PuppetModel *model); /* moves the motion on */
f32 Puppet_getMotionLength(PuppetModel *model, s32 slot, s32 layer); /* the length of the motion, in seconds */
f32 boss_Puppet_setTime(PuppetModel *model, s32 slot, f32 time); /* moves the motion to a time */
void *boss_Puppet_getModel(PuppetModel *model);  /* the skeleton */
WorldMatrix boss_getPointMatrix(void *skeleton, const char *point); /* the matrix of a point of the model */
WorldMatrix boss_getBoneMatrixByName(void *skeleton, const char *joint); /* the matrix of a joint */
void Puppet_addShapes(PuppetModel *model, const Octaword &shapes); /* the shapes for hits ... */
void Puppet_addCollision(PuppetModel *model, const Octaword &shapes); /* ... and for collisions (probably) */
void Puppet_show(PuppetModel *model, s32 visible);

/* effects and sounds */
void boss_Effect_init(boss_Effect *self, boss_bossBase *owner, const char *name, s32 place, s32 flags); /* gives it its name */
void boss_Sound_init(boss_Sound *self, boss_bossBase *owner, const char *name, s32 shared);
void boss_Attachment_setNode(boss_Attachment *self, const char *node); /* the point of the model */
void boss_Attachment_start(boss_Attachment *self); /* starts it */
void boss_Attachment_startAfter(boss_Attachment *self, f32 seconds); /* starts it after some seconds */
void boss_Attachment_stop(boss_Attachment *self); /* stops it */
void boss_Effect_kill(boss_Effect *self);  /* removes it at once */
void boss_Effect_setPosition(boss_Effect *self, u128 position); /* sets its place */
void playWeakPointHit(u128 position, u128 direction, f32 power, f32 size); /* the sparks of a hit (probably) */
void boss_debugMenu_setEffects(const char **effects, s32 count); /* the effects of the fight, for the debug menu */

/* the glow of lights, the keys, the flash and hits */
void boss_PaletteFade_init(boss_PaletteFade *self, void *model, const char *texture, const char *const *palettes, s32 count);
void boss_PaletteFade_update(boss_PaletteFade *self); /* moves it on */
void boss_PaletteFade_setPosition(boss_PaletteFade *self, f32 position); /* 0 is the first palette, 1 the last */
void boss_PaletteFade_setMode(boss_PaletteFade *self, s32 mode); /* 0: takes the position that is set */
void Pulse_start(boss_Spinner *self); /* turns slowly */
void Pulse_onHit(boss_Spinner *self); /* spins fast for a moment */
void Pulse_update(boss_Spinner *self); /* moves it on */
const void *colorFlash_getDamageKeys();            /* the colors of the flash after a hit */
void boss_ColorFlash_start(boss_ColorFlashBase *self, const void *colors, f32 strength, f32 rate); /* begins it */
void boss_ColorFlash_update(boss_ColorFlashBase *self); /* moves it on */
s32 boss_HitHistory_isNew(boss_HitHistory *self, const Hit *hit); /* the hit is new */
}

/* ---- Vectors ---------------------------------------------------------------------------------------------------------- */

/* Makes a name in a given place: Octaword_fromText with its hidden argument written out. matching device: all names of a
 * constructor lie in one place on the stack. */
extern "C" void Octaword_write(Octaword *out, const char *text) asm("Octaword_fromText");
static inline const Octaword &writeName(Octaword *out, const char *text)
{
    Octaword_write(out, text);
    return *out;
}

static inline const Name *nameOf(const Octaword &name) { return (const Name *)&name; }

/* Two numbers. matching device: pack the bits of two floats as words. */
static inline Words pair(f32 high, f32 low)
{
    Words v;
    asm("ppacw %0,%1,%2" : "=r"(v) : "r"(high), "r"(low));
    return v;
}

static inline u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)m2c_ee_ppacw(zw, xy);
}

/* The same vector. matching device: the upper half first, as the compiler of the game did in some places. */
static inline u128 vectorUpperFirst(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = pair(w, z);
    Words xy = pair(y, x);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The same vector. matching device: the two pairs have different types, which keeps them together. */
static inline u128 vectorMixed(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

/* Vectors in the general registers. */
static inline u128 add(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 subtract(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Vec)a, (Vec)b, (Vec)a); }
static inline u128 times(u128 v, f32 f) { return (u128)__builtin_mips5900_vmulf(15, (Vec)v, f, (Vec)v); }
/* Vectors in the registers of the vector unit. */
static inline Vec add(Vec a, Vec b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Vec subtract(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec times(Vec v, f32 f) { return __builtin_mips5900_vmulf(15, v, f, v); }
static inline u128 bits(Vec v) { return (u128)v; }

static inline Vec lengthSquared(Vec v)
{
    Vec sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

static inline f32 firstOf(Vec v)
{
    f32 x;
    /* matching device: the low word of a vector as a number. */
    asm("sll %0,%1,0" : "=r"(x) : "r"((s128)v));
    return x;
}

static inline f32 length(u128 v) { return __builtin_sqrtf(firstOf(lengthSquared((Vec)v))); }

static inline Vec normalize(Vec v)
{
    Vec square = lengthSquared(v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, square, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* v with another height. */
static inline u128 withHeight(u128 v, f32 y)
{
    Doublewords xy;
    /* matching device: insert a scalar in the second word without disturbing z and w. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    Doublewords zw = __builtin_mips5900_pcpyud((Doublewords)v, (Doublewords)v);
    return (u128)__builtin_mips5900_pcpyld(zw, xy);
}

/* A vector whose numbers can be read and written one by one. */
struct IndexedVector;

struct VectorLane {
    IndexedVector *const vector;
    const s32 lane;

    VectorLane(IndexedVector *v, s32 i) : vector(v), lane(i) {}
    void operator=(const VectorLane &from) const;
    u128 operator=(f32 number) const;
    operator f32() const;
};

struct IndexedVector {
    u128 q;
    VectorLane operator[](s32 lane) { return VectorLane(this, lane); }
};

inline void VectorLane::operator=(const VectorLane &from) const
{
    f32 number = simd_Vector_get(from.vector->q, from.lane);
    vector->q = simd_Vector_with(vector->q, lane, number);
}

inline u128 VectorLane::operator=(f32 number) const
{
    return vector->q = simd_Vector_with(vector->q, lane, number);
}

inline VectorLane::operator f32() const
{
    u128 turned;
    /* matching device: turn the vector until the number is the first one. The three empty instructions belong to it. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(turned) : "r"(lane * 4), "r"(vector->q));
    return firstOf((Vec)turned);
}

static inline f32 fourthOf(u128 v)
{
    return firstOf((Vec)m2c_ee_prot3w(m2c_ee_pcpyud(v, (s128)0)));
}

/* A short name: 16 bytes. */
struct ShortName {
    char text[16];
} __attribute__((aligned(16)));

/* Whether two halves of a name, or two short names, are the same. */
static inline s32 equalHalf(u128 a, u128 b)
{
    s128 same = m2c_ee_pceqw((s128)a, (s128)b);
    s32 result;
    /* matching device: reduce the four lane masks to a single result. */
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(result) : "r"(same));
    return result;
}

static inline bool isAlive(const Entity *self) { return (u32)self->state < ENTITY_DEAD; }

/* ---- Matrices --------------------------------------------------------------------------------------------------------- */

/* WorldMatrix once more, copied row by row. */
struct PlaceMatrix {
    u128 x, y, z, w;
    PlaceMatrix() {}
    PlaceMatrix(const PlaceMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

/* TranslationMatrix once more. matching device: rows of whole numbers, and the position is not reserved. */
struct RowMatrix {
    Words x, y, z;
    Vec w;
    RowMatrix() {}
    RowMatrix(const RowMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
    RowMatrix &operator=(const RowMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; return *this; }
};

static inline RowMatrix rowMatrix(Vec position)
{
    RowMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (Words)y;
    m.z = z;
    return RowMatrix(m);
}

static inline WorldMatrix rotationAboutX(f32 radians)
{
    WorldMatrix m;
    Matrix_construct(&m);
    f32 sine = fastSin(radians);
    f32 cosine = fastCos(radians);
    u128 x = vector(1.0f, 0.0f, 0.0f, 0.0f), y = simd_Vector_make(0.0f, cosine, sine, 0.0f),
         z = simd_Vector_make(0.0f, -sine, cosine, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return WorldMatrix(m);
}

static inline WorldMatrix operator*(const WorldMatrix &a, const WorldMatrix &b) { return multiplyMatrices(a, b); }

/* ---- Motions, parts, hits ---------------------------------------------------------------------------------------------- */

static inline bool isNone(const char *motion) { return !motion; }

/* matching device: macros, so that the four stores of each row stay in this order. */
#define SET_MOTION(entry, name_, motion_, loops_) \
    (entry.name = name_, entry.motion = motion_, entry.next = 0, entry.loops = loops_)
/* A motion that leads to another one. */
#define SET_MOTION_THEN(entry, name_, motion_, next_) \
    (entry.name = name_, entry.motion = motion_, entry.next = next_, entry.loops = isNone(next_))

/* Hit (boss_base.h) once more. matching device: with vectors as 128-bit numbers, so that copying it moves them as a whole. */
struct HitWords {
    u128 direction, position;
    f32 power;
    u8 pad24[0x30 - 0x24];
    u128 kind;
    s64 serial;
};

/* ---- What only this fight needs ------------------------------------------------------------------------------------------------ */

/* The length of one of 30 frames, in seconds. */
#define FRAME 0.03333333f

/* A time that never comes. */
#define NEVER 3.4028234663852886e+38f

/* WorldMatrix once more. matching device: copied row by row, and the rows are an array. */
struct StageMatrix {
    u128 row[4];
    StageMatrix() {}
    StageMatrix(const StageMatrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
};

struct MixedRowMatrix;

/* The camera whose view is shown. */
struct Camera {
    u8 pad00[0x80];
    f32 angle;              /* 0x80: of the view, radians */
};

/* A point of the stage. */
struct StagePoint {
    u8 pad00[0x20];
    u128 position;          /* 0x20 */
};

extern "C" {
extern void *D_0064943C;                /* the view of the game (probably) */
extern void *stagePlaceholders;                /* the points of the stage */
extern s64 D_006A2F28;                  /* number of the last hit */
void SceneCamera_setLens(void *view, f32 degrees, f32 near, f32 far); /* angle of the view, nearest and farthest distance */
void boss_createCamerasGoliac2();                   /* makes the cameras of this stage */
s32 gameMode_isTimeAttack();                    /* the stage is started again (probably) */
void boss_setEnemiesAllowed(s32 allowed);        /* whether enemies may come */
s32 boss_areEnemiesAllowed();                    /* whether they may */
s32 enemy_getCount();                    /* number of the enemies alive */
void boss_throwEnemy(const char *point, s32 limit, const char *enemy, const char *way, f32 seconds); /* throws an enemy into the stage */
StagePoint *PlaceholderTable_find(void *points, const Octaword &name); /* the point with this name */
f32 boss_getGeneralFloat(s32 row, s32 column); /* a number of b_GenelalFloatTbl.exdb */
void boss_DemoEvent_setPlace(boss_DemoEvent *self, const PlaceMatrix *place); /* where the player stands after the demo */
void boss_pushPlayerTo(u128 position);      /* puts the player there */
void *getAreaValues();                  /* numbers that stay when a stage is loaded again */
s32 Variables_getNumber(void *numbers, const Octaword &name); /* reads one, 0 if there is none (probably) */
void Variables_setNumber(void *numbers, const Octaword &name, s32 number); /* writes one */
Entity *getPlayer();
void Entity_kill(Entity *entity);
extern f32 game_pictureTime;                  /* seconds per frame */
char *strstr(const char *, const char *);
int strcmp(const char *, const char *);

/* motions without a model */
s32 boss_Motion_findTrack(boss_Motion *self, const char *track); /* the number of a track */
StageMatrix boss_Motion_getMatrix(boss_Motion *self, s32 track); /* its matrix at the present time ... */
u128 boss_Motion_getPosition(boss_Motion *self, s32 track);        /* ... its position ... */
StageMatrix boss_Motion_getRotation(boss_Motion *self, s32 track); /* ... its rotation ... */
u128 boss_Motion_getScale(boss_Motion *self, s32 track);        /* ... its scale */
f32 boss_Motion_advance(boss_Motion *self);   /* moves it on by one frame */

/* the scenery */
void *getSceneManager();                  /* the scenes that are loaded */
void *SceneManager_getFirst(void *scenes);      /* the first of them (probably) */
void *SceneManager_find(void *scenes, const Octaword &name); /* the scene with this name */
s32 Scene_getModelCount(void *scene);         /* number of its objects */
char *Scene_getModelAt(void *scene, s32 number); /* an object; it begins with its name */
SceneryModel *Scene_createModel(void *scene, const Octaword &object, const WorldMatrix *matrix, s32 mode); /* puts an object into it */
void Scene_deleteModel(void *scene, SceneryModel *model); /* takes it out */
s32 Model_getShapes(void *skeleton);      /* its shapes */
Octaword *SensorSet_getName(s32 shapes, s32 shape); /* the name of a shape */
s32 Animator_lookUpNode(void *joints, const Octaword &name, s32 mode); /* the number of a joint */
WorldMatrix *Animator_getLocalMtxArray(void *joints); /* the matrices of all joints */
void Model_setTextureOffset(void *skeleton, const Octaword &texture, s32 layer, u128 distance); /* moves a texture on the model */

/* Model_setMatrix with another type of matrix, handed over by value. */
s32 placeModel(SceneryModel *model, RowMatrix matrix) asm("Model_setMatrix");
/* The same with StageMatrix. */
s32 placeModelAt(SceneryModel *model, const StageMatrix &matrix) asm("Model_setMatrix");

/* boss_getBoneMatrixByName with a given place for the result. */
WorldMatrix *writeJointMatrix(WorldMatrix *out, void *skeleton, const char *joint) asm("boss_getBoneMatrixByName");

/* boss_getPointMatrix with other types of matrix. */
StageMatrix pointMatrix(void *skeleton, const char *point) asm("boss_getPointMatrix");
void writePointMatrix(PlaceMatrix *out, void *skeleton, const char *point) asm("boss_getPointMatrix");
s32 placeModelOn(SceneryModel *model, const PlaceMatrix *matrix) asm("Model_setMatrix");

/* camera */
void boss_ControlCamera_setEye(u128 eye);           /* where the camera stands */
void boss_ControlCamera_setTarget(u128 target);        /* what it looks at */
Camera *cameras_getCurrent();                /* the camera that is shown now */

/* effects, sounds, streams */
void boss_Effect_setMatrix(boss_Effect *self, WorldMatrix matrix); /* sets its matrix */
void boss_Effect_setDirection(boss_Effect *self, u128 direction); /* sets its direction */
void boss_Effect_setUniformScale(boss_Effect *self, f32 scale); /* sets its size, the same for all axes */
void boss_Attachment_setStopsWithIt(boss_Attachment *self, s32 stops);   /* whether it ends with the object */
void boss_Attachment_setPlace(boss_Attachment *self, s32 place);   /* how it follows its owner */
void boss_Stream_resume(boss_Stream *self);  /* goes on after a pause */
void boss_Stream_pause(boss_Stream *self);  /* pauses it */
s32 EffectHandle_isAlive(EffectReference *effect);     /* the effect still runs */
void *EffectHandle_placement(EffectReference *effect);   /* the running effect */
EffectReference *effects_playAlong(EffectReference *out, const Octaword *name, u128 position, u128 scale, u128 direction); /* starts one */
void SoundHandle_construct(s32 *self, s32 number);      /* a sound that does not play */

/* models */
const char *boss_Puppet_getCurrentMotion(PuppetModel *model);  /* the name of its motion */
f32 boss_Puppet_getTime(PuppetModel *model, s32 slot); /* the time of its motion */
void boss_ColorFlash_apply(boss_ColorFlash *self);      /* gives the model its color */
void shadow_addAt(const MixedRowMatrix *place, f32 radius, f32 alpha); /* a round shadow (probably) */

/* hits */
void boss_HitList_deliver(boss_HitList *self); /* deals the hits of the list */
void writeShapesOnThickLine(FoundShapes *out, u128 from, u128 to, f32 radius, Entity *finder, s32 mask)
    asm("FoundObjects_constructInCapsule");               /* the shapes along a thick line */
void *Exploade_create(const Octaword &name, const char *kind, u128 position, u128 direction, Entity *source);
void *ReturnBullet_create(const Octaword &name, const char *kind, u128 position, u128 direction, Entity *source, Entity *target);
s32 boss_pickWeighted(s32 *weights, s32 count); /* draws an index; larger weights come more often */

/* vectors and matrices */
StageMatrix *Matrix_invert(StageMatrix *out, const StageMatrix *matrix); /* the inverse */
WorldMatrix *Matrix_fromQuaternion(WorldMatrix *out, u128 quaternion);
u128 simd_withW(u128 axis, f32 w);   /* a quaternion from its two parts */
WorldMatrix *matrix_setScaling(WorldMatrix *out, u128 factors); /* in goliac2.cpp */
}

/* self->getWorldMatrix(), written to a given place. matching device: no copy of the result. */
static inline void writeWorldMatrix(WorldMatrix *out, boss_bossBase *self)
{
    typedef void (*Function)(WorldMatrix *, boss_bossBase *);
    (*(Function **)self)[0x2C / 4](out, self);
}

static inline s64 nextSerial() { return D_006A2F28++; }

/* matrix * v */
static inline Vec transform(const StageMatrix &m, Vec v)
{
    Vec sum = __builtin_mips5900_vmulbc(15, (Vec)m.row[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)m.row[1], v, 2, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)m.row[2], v, 4, v);
    return __builtin_mips5900_vmaddbc(15, sum, (Vec)m.row[3], v, 8, v);
}

/* The vector x, y, z, w. matching device: as vector, with the pairs as words. */
static inline u128 wordVector(f32 x, f32 y, f32 z, f32 w)
{
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* RowMatrix once more. matching device: its rows have different types, which gives the order in which they are written. */
struct MixedRowMatrix {
    u128 x;
    Words y;
    u128 z;
    Vec w;
    MixedRowMatrix() {}
    MixedRowMatrix(const MixedRowMatrix &m) { x = m.x; y = m.y; z = m.z; w = m.w; }
};

static inline MixedRowMatrix mixedRowMatrix(u128 position)
{
    MixedRowMatrix m;
    Matrix_construct(&m);
    Vec place = (Vec)position;
    Vec w;
    /* matching device: reserve the destination. XYZ and W are both written before use. */
    asm("" : "=j"(w));
    w = __builtin_mips5900_vmove(7, place, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (u128)x;
    m.y = (Words)y;
    m.z = (u128)z;
    return MixedRowMatrix(m);
}

/* The same without the reservation. */
static inline MixedRowMatrix mixedRows(u128 position)
{
    MixedRowMatrix m;
    Matrix_construct(&m);
    Vec place = (Vec)position;
    Vec w;
    w = __builtin_mips5900_vmove(7, place, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (u128)x;
    m.y = (Words)y;
    m.z = (u128)z;
    return MixedRowMatrix(m);
}

static inline void setRows(WorldMatrix &out, const MixedRowMatrix &m)
{
    out.row[0].q = m.x;
    out.row[1].q = (u128)m.y;
    out.row[2].q = m.z;
    out.row[3].q = (u128)m.w;
}

/* translationMatrix once more. matching device: without the reservation. */
static inline TranslationMatrix plainTranslation(u128 position)
{
    TranslationMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = (Doublewords)x;
    m.y = y;
    m.z = (Doublewords)z;
    return TranslationMatrix(m);
}

/* rowMatrix once more. matching device: the position in the type in which it was made. */
static inline RowMatrix rowMatrixOfWords(Words position)
{
    RowMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.w = w;
    m.x = x;
    m.y = (Words)y;
    m.z = z;
    return RowMatrix(m);
}

/* The matrix that moves by position. */
static inline StageMatrix placeMatrix(u128 position)
{
    StageMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.row[3] = (u128)w;
    m.row[0] = (u128)x;
    m.row[1] = (u128)y;
    m.row[2] = (u128)z;
    return StageMatrix(m);
}

static inline StageMatrix inverse(const StageMatrix &matrix)
{
    StageMatrix m;
    Matrix_construct(&m);
    return StageMatrix(*Matrix_invert(&m, &matrix));
}

static inline StageMatrix operator*(const StageMatrix &left, const StageMatrix &right)
{
    StageMatrix product;
    Matrix_construct(&product);
    Matrix_multiply(&product, &left, &right);
    return product;
}

/* A random place up to 5 units beside the middle of a field. */
static inline u128 placeInField(Vec middle)
{
    Vec beside = (Vec)withHeight(randomDirectionInSpace(), 0.0f);
    return bits(add(middle, times(beside, 5.0f)));
}

/* placeMatrix with the rows of WorldMatrix. */
static inline WorldMatrix placeRows(u128 position)
{
    WorldMatrix m;
    Matrix_construct(&m);
    Vec w;
    w = __builtin_mips5900_vmove(7, (Vec)position, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    Doublewords zero = (Doublewords)(__int128_t)0;
    Doublewords last = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)vuUnitW));
    Doublewords y = __builtin_mips5900_pcpyud(last, zero);
    Words x = __builtin_mips5900_prot3w((Words)y);
    Words z = __builtin_mips5900_prot3w(x);
    m.row[3].q = (u128)w;
    m.row[0].q = (u128)x;
    m.row[1].q = (u128)y;
    m.row[2].q = (u128)z;
    return WorldMatrix(m);
}

/* The unit matrix. */
static inline PlaceMatrix unitMatrix()
{
    PlaceMatrix m;
    Matrix_construct(&m);
    Doublewords zero = (Doublewords)(__int128_t)0;
    u128 row = (u128)vuUnitW;
    Doublewords w = __builtin_mips5900_pcpyud(zero, (Doublewords)__builtin_mips5900_prot3w((Words)row));
    u128 y = (u128)__builtin_mips5900_pcpyud(w, zero);
    u128 x = (u128)__builtin_mips5900_prot3w((Words)y);
    row = (u128)__builtin_mips5900_prot3w((Words)x);
    m.w = (u128)w;
    m.y = y;
    m.x = x;
    m.z = row;
    return PlaceMatrix(m);
}

static inline Vec dotProduct(Vec a, Vec b)
{
    Vec sum = __builtin_mips5900_vmul(15, a, b, a);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    return __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
}

/* The quaternion of the shortest turn from one direction to another. */
static inline u128 turnBetween(Vec from, Vec to)
{
    f32 s = firstOf(dotProduct(from, to)) + 1.0f;
    s = __builtin_sqrtf(s + s);
    Vec axis = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(from, to), to, from);
    axis = times(axis, 1.0f / s);
    return simd_withW((u128)axis, s * 0.5f);
}

static inline WorldMatrix rotationOf(u128 quaternion)
{
    WorldMatrix m;
    Matrix_construct(&m);
    return *Matrix_fromQuaternion(&m, quaternion);
}

static inline WorldMatrix operator*(const WorldMatrix &a, const RowMatrix &b) { return multiplyMatrices(a, b); }
static inline WorldMatrix operator*(const WorldMatrix &a, const MixedRowMatrix &b) { return multiplyMatrices(a, b); }


#endif
