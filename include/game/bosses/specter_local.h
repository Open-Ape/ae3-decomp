#ifndef GAME_BOSSES_SPECTER_LOCAL_H
#define GAME_BOSSES_SPECTER_LOCAL_H

/*
 * What specter.cpp needs: the functions of other files that they call, and small helpers for vectors, names and
 * matrices. The functions declared at the start belong to other files; the comments say what they do.
 */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "game/bosses/specter.h"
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

/* Where a line meets the stage. */
struct LineHit {
    u128 point;             /* the fourth number: the share of the line up to it */
    u128 normal;            /* 0x10 */
    u8 pad20[0x2C - 0x20];
    bool found;             /* 0x2C */
};

/* The unit matrix as the rotation of a shape. */
struct UnitRows {
    Doublewords x, y, z;
    Words w;
};

extern "C" {
extern u8 gameRandom[];                 /* the random numbers of the game */
s32 Random_int(void *random, s32 low, s32 high); /* a number from low to high - 1 */
int sprintf(char *, const char *, ...);
f32 fastSin(f32 radians);
f32 fastCos(f32 radians);

/* tables */
s32 configPool_findTable(const char *file, s32 type); /* opens a table */
s32 boss_isRematch();                    /* 1 if the player fights this boss again */

/* the player and other objects */
s32 isPlayer(Entity *entity);
bool boss_isPlayerAlive();                   /* the player is alive */
u128 boss_getPlayerPosition();                   /* the place of the player */
u128 boss_getDirectionToPlayer(u128 from);          /* the level direction from a point to the player */
void boss_holdPlayer();                   /* stops the player for a demo */
s32 boss_isSkipPressed();                    /* the button that ends a demo was pressed */
s32 boss_getHero();                    /* who the player is: 0 Satoru, 1 Sayaka */
void entities_killKinds(s32 mask);
void *Bullet_create(const Octaword &name, const char *kind, u128 position, u128 direction, Entity *source);
u128 boss_rotateTowardAndStop(u128 from, u128 to, f32 speed); /* turns a direction about Y toward another, radians per second */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w); /* the four numbers as a vector */
f32 simd_Vector_get(u128 v, s32 lane);    /* one number of v */
u128 simd_Vector_with(u128 v, s32 lane, f32 number); /* v with one number changed */

/* camera and picture */
void boss_switchCamera(const char *camera, f32 seconds); /* changes to a camera of the stage */
void boss_Util_MotionCamera_setUsesZoom(boss_Util_MotionCamera *self, s32 usesZoom);
void boss_Util_MotionCamera_remove(boss_Util_MotionCamera *self); /* removes it */
void screenFade_fromBlack(f32 seconds);        /* the picture appears */
void screenFade_toWhite(f32 seconds);        /* the picture becomes white */
void screenFade_fromWhite(f32 seconds);        /* the white goes away */
void cameras_shake(f32 height, f32 swings, f32 seconds, f32 unknown); /* shakes the picture */

/* events and streams */
void stageCommand_beginModelEvent(boss_DemoEvent *event); /* the game waits for this event */
void boss_DemoEvent_end(boss_DemoEvent *self);  /* ends it */
s32 boss_Stream_hasStarted(boss_Stream *self);   /* it has begun; true after 10 seconds in any case */

void collision_addBox(s32 mask, u128 center, const void *rotation, u128 size, Entity *owner, s32 number); /* in this frame others can hit a box */
void FoundObjects_constructInSphere(FoundShapes *out, u128 center, f32 radius, Entity *finder, u8 mask); /* the shapes near a point */
void FoundObjects_constructOnLine(FoundShapes *out, u128 from, u128 to, Entity *finder, u8 mask); /* the shapes along a line */
void LineHit_construct(LineHit *out, u128 from, u128 to, Entity *finder, s32, s32); /* the first wall along a line */

/* models and motions */
void boss_Puppet_play(PuppetModel *model, const char *motion); /* plays a motion */
void boss_Puppet_update(PuppetModel *model); /* moves the motion on */
void *boss_Puppet_getModel(PuppetModel *model);  /* the skeleton */
WorldMatrix boss_getPointMatrix(void *skeleton, const char *point); /* the matrix of a point of the model */
void Puppet_addShapes(PuppetModel *model, const Octaword &shapes); /* the shapes for hits ... */
void Puppet_addCollision(PuppetModel *model, const Octaword &shapes); /* ... and for collisions (probably) */
void Puppet_setPosition(PuppetModel *model, const u128 *position);
void Puppet_setDirection(PuppetModel *model, u128 direction);
void Puppet_show(PuppetModel *model, s32 visible);
void Model_setTintColor(void *skeleton, u128 color); /* mixes a color into the model ... */
void Model_setTintShare(void *skeleton, f32 share);  /* ... this much of it ... */
void Model_enableTint(void *skeleton, s32 on);     /* ... if it is on */

/* effects and sounds */
void boss_Effect_init(boss_Effect *self, boss_bossBase *owner, const char *name, s32 place, s32 flags); /* gives it its name */
void boss_Sound_init(boss_Sound *self, boss_bossBase *owner, const char *name, s32 shared);
void boss_Attachment_setNode(boss_Attachment *self, const char *node); /* the point of the model */
void boss_Attachment_start(boss_Attachment *self); /* starts it */
void boss_Attachment_startAfter(boss_Attachment *self, f32 seconds); /* starts it after some seconds */
void boss_Attachment_stop(boss_Attachment *self); /* stops it */
void boss_Effect_kill(boss_Effect *self);  /* removes it at once */
void boss_Effect_setPosition(boss_Effect *self, u128 position);
void boss_debugMenu_setEffects(const char **effects, s32 count); /* the effects of the fight, for the debug menu */

/* the debug menus of an object */
void boss_DebugMenus_addFloat(boss_DebugMenus *menus, f32 step, f32 low, f32 high, Entity *owner, s32 page, const char *title, f32 *number);

/* the glow of lights, the keys, the flash and hits */
const void *colorFlash_getDamageKeys();            /* the colors of the flash after a hit */
void boss_ColorFlash_start(boss_ColorFlashBase *self, const void *colors, f32 strength, f32 rate); /* begins it */
void boss_ColorFlash_update(boss_ColorFlashBase *self); /* moves it on */
s32 boss_HitHistory_isNew(boss_HitHistory *self, const Hit *hit); /* the hit is new */
}

/* ---- Vectors ---------------------------------------------------------------------------------------------------------- */

/* The largest number that the floating point unit of the console knows. */
static inline f32 largestNumber() { return 6.80564693e38f; }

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

/* The same vector. matching device: the two pairs have different types, which keeps them together. */
static inline u128 vectorMixed(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

static inline u128 zeroVector()
{
    /* matching device: one register for all numbers. */
    f32 zero = 0.0f;
    Words both;
    asm("ppacw %0,%1,%1" : "=r"(both) : "r"(zero));
    return (u128)__builtin_mips5900_ppacw(both, both);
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

/* matching device: takes the vector by its address, which keeps the compiler from turning last calls into jumps. */
static inline u128 bitsOf(const Vec &v) { return (u128)v; }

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
    f32 number;
    asm("sll %0,%1,0" : "=r"(number) : "r"(turned));
    return number;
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

static inline bool hasName(const Entity *entity, const Octaword &name)
{
    return equalHalf(entity->name.lo, name.lo) && equalHalf(entity->name.hi, name.hi);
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

/* m * v */
static inline u128 transform(const PlaceMatrix &m, u128 vector)
{
    Vec v = (Vec)vector;
    Vec sum = __builtin_mips5900_vmulbc(15, (Vec)m.x, v, 1, (Vec)m.x);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)m.y, v, 2, (Vec)m.y);
    sum = __builtin_mips5900_vmaddbc(15, sum, (Vec)m.z, v, 4, (Vec)m.z);
    return (u128)__builtin_mips5900_vmaddbc(15, sum, (Vec)m.w, v, 8, (Vec)m.w);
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

static inline void addPart(boss_PartList &parts, boss_Part *part)
{
    boss_Part **slots = parts.part;
    s32 number = parts.count;
    slots[number] = part;
    parts.count = number + 1;
}

static inline void awaitAnyMotion(boss_bossBase *self)
{
    self->awaitedMotion = 0;
    self->awaitsMotion = true;
}

#endif
