#ifndef GAME_GADGETS_WEAPONS_COMMON_H
#define GAME_GADGETS_WEAPONS_COMMON_H

/*
 * What the weapons have in common. A weapon here is an object of its own (Entity): a shot, a bomb, a trap, a shock wave. The one
 * who fires it calls Bullet_create, Grenade_create and so on and then forgets it; the weapon flies, hits and removes itself.
 *
 * Its numbers, model, effects and sounds come from a row of a table of the game (w_bullet.exdb, w_missile.exdb, ...). The row is
 * chosen by its name. The fields of the ...Params structs here have the names of the columns, written as effHit for eff_hit;
 * only searchAngle and searchLength of ReturnBulletParams are SerchAngle and SerchLength in the table.
 *
 * Who wants to know what becomes of a weapon asks it for its part "weapon" (query): a WeaponLink.
 */

#include "game/gadgets/camera.h"
#include "m2c_ee_packed.h"
#include "random_range.h"

/* The kind of a weapon, WeaponLink::kind. It says which struct WeaponLink::params points to. */
enum WeaponKind {
    WEAPON_BULLET = 0,
    WEAPON_STONE = 1,
    WEAPON_MISSILE = 2,
    WEAPON_GRENADE = 3,
    WEAPON_BANANA_TRAP = 4,
    WEAPON_PARALYZER = 5,
    WEAPON_RETURN_BULLET = 6
};

/* What happened to a weapon. */
enum WeaponEvent {
    WEAPON_FLIES = 0,           /* nothing yet */
    WEAPON_EXPIRED = 1,         /* its time is over; a ReturnBullet says this as well when a hit ends it */
    WEAPON_HIT_OBJECT = 2,
    WEAPON_HIT_WALL = 3,
    WEAPON_WAS_HIT = 4          /* somebody hit it, for example the player with the club */
};

/* The circumstances of a WeaponEvent. */
struct WeaponReport {
    Entity *weapon;
    u128 position;
    u128 velocity;              /* units per second; (0, 1, 0) for a grenade, only the direction for a Paralyzer */
    u128 direction;             /* where it flew, or the normal of the wall; (0, 1, 0) for a grenade */

    WeaponReport() {}
    WeaponReport(Entity *entity, Vector place, Vector speed, Vector heading)
        : weapon(entity), position((u128)place), velocity((u128)speed), direction((u128)heading)
    {
    }
};

/* Gets the events of a weapon at once. Which weapon tells which events is in docs/game/gadgets/weapons.md; a BananaTrap tells
 * none. The class names WeaponListener and WeaponLink are ours. */
struct WeaponListener {
    virtual void onExpired(WeaponReport report);
    virtual void onHitWall(WeaponReport report);
    virtual void onHitObject(WeaponReport report);
    virtual void onWasHit(WeaponReport report);
};

/* The part "weapon" of a weapon: what others may know and change. kind and params are right only after a query, which sets them. */
struct WeaponLink {
    s32 kind;                   /* WeaponKind */
    void *params;               /* its row of the table; after a query a copy of its own, which may be changed */
    u32 event;                  /* WeaponEvent: the last one */
    Entity *target;             /* what it hit last */
    WeaponListener *listener;   /* or 0; set by weapon_setListener */
};

/* What a new weapon has. Macros, so that the compiler sees every field as an offset from the weapon. */
#define CLEAR_LINK(link) \
    do { \
        (link).kind = 0; \
        (link).params = 0; \
        (link).event = WEAPON_FLIES; \
        (link).target = 0; \
        (link).listener = 0; \
    } while (0)

#define CLEAR_EFFECT(effect) \
    do { \
        (effect).index = -1; \
        (effect).serial = -1; \
    } while (0)

struct LetterSet;
extern "C" s32 LetterFlags_parse(const LetterSet *, const simd::Octaword &text);

/* The object is still in the world. */
static inline bool isAlive(const Entity *object) { return (u32)object->state < ENTITY_DEAD; }

/* A set of letters (three bytes each); find tells which of them are in a text: bit 0 for the first one, and so on. */
struct LetterSet {
    s32 count;
    s32 *letters;

    LetterSet(const char *text);
    ~LetterSet();
    s32 find(const simd::Octaword &text) const { return LetterFlags_parse(this, text); }
};

/* An object whose shape was found by a search. */
struct ShapeHit {
    Entity *entity;
    s32 shape;                  /* which of its shapes, for Entity::onHit */
};

/* What a search for shapes found. */
struct ShapeList {
    ShapeHit *items;
    s32 count;
    u8 found;

    ~ShapeList();
};

/* matching device: each of the three searches returns a type of its own, so that every list gets its own place on the stack. */
struct SphereShapes : ShapeList {};
struct LineShapes : ShapeList {};
struct CapsuleShapes : ShapeList {};

extern "C" s64 D_006A2F28;    /* the serial for the next blow; see Hit::serial */

/* matching device: the same as Hit (entity.h) with 128-bit numbers for the vectors. */
struct HitWords {
    u128 direction, position;
    f32 power;
    u128 kind;
    s64 serial;
};

/* The same for a blow that hits once and gets a serial of its own. */
struct NewHitWords : HitWords {
    NewHitWords(u128 way, u128 place, f32 damage, u128 attribute, s32 shape)
    {
        s64 value = D_006A2F28;
        /* matching device: the number waits in this register. */
        register s64 number asm("t3") = value;
        /* matching device: the shape is read before the number is counted up. */
        asm("" : "+r"(value) : "r"(shape));
        D_006A2F28 = value + 1;
        direction = way;
        kind = attribute;
        position = place;
        power = damage;
        serial = number;
    }
};

static inline s64 nextSerial() { return D_006A2F28++; }

/* matching device: the volatile read orders the number after the loads before it, and the register keeps the result in t2. */
static inline s64 nextSerialInOrder()
{
    u64 next = *(volatile u64 *)&D_006A2F28;
    register u64 number asm("t2") = next;
    ++next;
    *(u64 *)&D_006A2F28 = next;
    return number;
}

/* The first functions in the table of an Entity. */
struct EntityTable {
    void *functions[6];
    s32 (*onHit)(Entity *, Entity *, s32, const Hit *);
};

/* What Entity::onHit says. 0: no effect; 2: for example a hit without damage. A missile ends at each of them but 0. */
enum HitResult {
    HIT_COUNTS = 1,
    HIT_THROWN_BACK = 3         /* the target throws the weapon back */
};

/* How loud a bullet is that hits a wall, Noise::priority. */
enum { NOISE_BULLET = 2 };

/* The loudest noise of this frame in the mini game "Mesal Gear Solid", for the guards. */
struct Noise {
    u128 position;
    s32 priority;               /* a louder one takes its place */
};

/* A set of kinds of objects: one bit for each EntityKind. */
struct EntityKinds {
    u32 bits;

    EntityKinds(s32, s32, s32, s32, s32, s32, s32, s32);    /* 0 for none */
};

struct BulletParams;
struct StoneParams;
struct MissileParams;
struct GrenadeParams;
struct BananaTrapParams;
struct ParalyzerParams;
struct Marks;                   /* named places on a model */
struct WallHit;

/* The kind of the shapes that weapons enter and look for, a bit. The slingshot aims at the same ones. */
enum { SHAPE_HITTABLE = 4 };

/* How far below a weapon its shadow is still seen, units. */
#define SHADOW_DEPTH 80.0f

extern "C" {
/* ---- in src/game/gadgets/weapons.cpp ---- */
s32 weapon_playSound(Vector position, const simd::Octaword &sound);
Vector weapon_getAimPoint(Entity *target, Vector from);
Matrix matrix_facing(Vector direction);
void weapon_report(WeaponLink *link, u32 event, WeaponReport report);
void weapons_beginStage();
void weapons_endStage();
BulletParams *weapon_getBulletParams(const WeaponLink *link);
StoneParams *weapon_getStoneParams(const WeaponLink *link);
MissileParams *weapon_getMissileParams(const WeaponLink *link);
GrenadeParams *weapon_getGrenadeParams(const WeaponLink *link);
BananaTrapParams *weapon_getBananaTrapParams(const WeaponLink *link);
ParalyzerParams *weapon_getParalyzerParams(const WeaponLink *link);
bool weapon_setListener(Entity *weapon, WeaponListener *listener);

/* ---- other areas ---- */
f32 Animator_getLength(Animator *, s32);                 /* length of the motion, seconds */
void Animator_setFirstTime(Animator *, f32 time);           /* puts the model to this time of the motion */
void Animator_setMotionByName(Animator *, const simd::Octaword &motion);
/* Starts an effect with this direction and size; an empty name gives none. The function belongs to
 * the original file before this one. */
EffectNumber *startScaledEffect(EffectNumber *result, u128 position, const simd::Octaword &effect, u128 direction, f32 size);
void EffectPlacement_setMatrix(EffectObject *, const Matrix &); /* puts an effect to another place */
/* A place with a direction: the y axis of the matrix looks along it. */
void Matrix_fromYAxis(Matrix *out, Vector direction, Vector position);

void Entity_kill(Entity *);
Entity *EntityHandle_get(EntityHandle *);              /* the object of a handle */

/* The objects whose shapes touch a sphere, a line, or a sphere that moves along a line. kinds: SHAPE_HITTABLE. */
SphereShapes FoundObjects_constructInSphere(Vector center, f32 radius, Entity *ignored, u8 kinds);
/* The first wall that a sphere touches on its way. Walls of the kind with the number leftOut do not count, probably. */
void LineHit_constructAnyRadius(WallHit *out, Vector from, Vector to, Entity *ignored, f32 radius, s32 leftOut, s32);
LineShapes FoundObjects_constructOnLine(Vector from, Vector to, Entity *ignored, u8 kinds);
CapsuleShapes FoundObjects_constructInCapsule(Vector from, Vector to, f32 radius, Entity *ignored, u8 kinds);
/* Enters a sphere as a shape of an object for this frame; others find it with the functions above. */
void collision_addSphere(s32 kinds, u128 center, f32 radius, Entity *object, s32 shape);
void shadow_addBelow(Vector position, s32, f32 size, f32 height);   /* a round shadow on the ground up to so far below */

void *configPool_findTable(const char *file, s32);         /* a table of the game */
SceneLayer *SceneManager_find(SceneLayerList *, const simd::Octaword &name);
/* Makes a model and shows it. */
ModelObject *Scene_createModel(SceneLayer *, const simd::Octaword &model, const Matrix &place, s32);
void Scene_deleteModel(SceneLayer *, ModelObject *);    /* deletes a model */
s32 Model_setMatrix(ModelObject *, const Matrix *);   /* puts a model to another place */
void Model_enableTint(ModelObject *, s32 on);          /* the model is mixed with a color: */
void Model_setTintShare(ModelObject *, f32 part);        /* how much of it, 0 to 1 */
void Model_setTintColor(ModelObject *, Vector color);
void *getShapeFiles();
void ShapeFiles_applyTo(void *, const simd::Octaword &file, ModelObject *);  /* gives a model the marks of a file */
Marks *Model_getMarks(ModelObject *);
s32 LocatorSet_getMatrixByName(Marks *, const simd::Octaword *name, Matrix *out);    /* the place of a mark in the world, or false */

s32 SHandle_isAlive(s32 sound);                       /* is it still heard? */
void sound_stop(s32 sound, s32 how);             /* ends it */
s32 stage_isSnakeGame();                                /* is this a stage of the mini game "Mesal Gear Solid"? */
extern Noise D_00693E90;

u128 randomHorizontalDirection();                               /* a random direction along the ground, length 1 */
u128 randomDirectionInSpace();                               /* a random direction, length 1 */
Matrix *matrix_setScaling(Matrix *out, u128 factors);   /* the matrix that stretches by these */
f32 simd_getX(Vector v);                        /* the x and the z of a vector */
f32 simd_getZ(Vector v);
Matrix *Matrix_fromQuaternion(Matrix *out, Vector quaternion);
Vector simd_withW(Vector v, f32 w);              /* v with another w */
u128 simd_Vector_with(u128 v, s32 lane, f32 value);    /* v with another number at this place */
Vector simd_multiplyQuaternions(Vector a, Vector b);           /* the turn b, then the turn a (quaternions) */
}

/* matching device: compared through an exclusive or, so that the result stays a flag. */
static inline bool is(s32 a, s32 b) { return (a ^ b) == 0; }

/* A test whether a sphere on its way from one point to another touches the ground, a wall or the ceiling. */
struct WallHit {
    u128 point;                 /* of the middle of the sphere; w is the part of the way up to there, 0 to 1 */
    u128 normal;                /* 0x10 */
    s32 unknown_20, unknown_24, unknown_28;
    u8 found;                   /* 0x2C */

    WallHit() {}
    WallHit(const Vector &from, const Vector &to, Entity *const &ignored, f32 radius, s32 leftOut)
    {
        LineHit_constructAnyRadius(this, from, to, ignored, radius, leftOut, 0);
    }
};

/* ---- Names ---- */

/* The part of an object that says that it is a weapon. */
static const Name16 WEAPON_PART = {"weapon"};

/* matching device: compared as packed words. */
static inline s32 sameWords(u128 a, u128 b)
{
    VectorWords equal = __builtin_mips5900_pceqw((VectorWords)a, (VectorWords)b);
    s32 same;
    asm("ppach %0,$0,%1\n\tnor %0,$0,%0\n\tsltiu %0,%0,1" : "=r"(same) : "r"(equal));
    return same;
}

/* matching device: a name that is copied as bytes: the compiler then keeps the copy in its place among the other loads and
 * stores. */
struct TextCopy {
    u8 text[32];

    TextCopy() {}
    TextCopy(const char *from) { ((void (*)(TextCopy *, const char *))Octaword_fromText)(this, from); }
    TextCopy(const simd::Octaword &name) { *this = (const TextCopy &)name; }
    TextCopy &operator=(const simd::Octaword &name) { return *this = (const TextCopy &)name; }
    operator const simd::Octaword &() const { return *(const simd::Octaword *)this; }
} __attribute__((aligned(16)));

/* matching device: the same as eight numbers. */
struct NameAsWords {
    s32 words[8] __attribute__((aligned(16)));

    NameAsWords(const char *from) { ((void (*)(NameAsWords *, const char *))Octaword_fromText)(this, from); }
    NameAsWords(const simd::Octaword &name) { *this = (const NameAsWords &)name; }
    operator const simd::Octaword &() const { return *(const simd::Octaword *)this; }
};

/* The empty name. */
struct NoName : TextCopy {
    NoName()
    {
        VectorWords none = (VectorWords)(s128)0;
        ((VectorWords *)text)[0] = none;
        ((VectorWords *)text)[1] = none;
    }
};

/* Is a name of a row the same as a TextCopy? A macro, so that the compiler sees the name as an offset from the row. */
#define SAME_NAME(name, other) \
    (sameWords((u128)(const VectorWords &)(name).lo, (u128)((const VectorWords *)(other).text)[0]) \
     && sameWords((u128)(const VectorWords &)(name).hi, (u128)((const VectorWords *)(other).text)[1]))

static inline bool isEmpty(const simd::Octaword &name) { return sameName(name, NoName()); }

/* ---- Numbers of a vector ---- */

/* A vector as one 128-bit number, as some functions want it, and back.
 * matching device: (u128)x, bits(x) and (const u128 &)x are the same number. The last one makes the compiler read x as a 128-bit
 * number, which it keeps in order with the other loads and stores of such numbers. */
static inline u128 bits(Vector v) { return (u128)v; }
static inline Vector asVector(u128 v) { return (Vector)v; }

/* matching device: a vector that is read as one 128-bit number, which keeps the order of the loads and stores. */
static inline Vector inOrder(const Vector &v) { return (Vector)(const u128 &)v; }

/* One of the four numbers of a vector.
 * matching device: the original shifts the vector by a number of bytes that it calculates. */
static inline f32 numberOf(Vector v, s32 index)
{
    u128 shifted;
    asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(shifted) : "r"(index * 4), "r"(v));
    return getX((Vector)shifted);
}

/* The same for a vector in memory, to read or to change. */
struct Lane {
    Vector *vector;
    s32 index;

    Lane(Vector *from, s32 number) : vector(from), index(number) {}
    Lane(const Lane &other) : vector(other.vector), index(other.index) {}
    operator f32() const { return numberOf(*vector, index); }
    void operator=(f32 value) const { *vector = asVector(simd_Vector_with(bits(*vector), index, value)); }
};

/* The same as packPair, as a vector of words. matching device: the registers depend on the type. */
static inline VectorWords wordPair(f32 low, f32 high)
{
    VectorWords pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

/* matching device: packWords makes a pair of numbers and pack the vector (x, y, z, w), both through plain 128-bit numbers, which
 * the compiler does not make in advance. */
static inline u128 packWords(f32 low, f32 high)
{
    u128 pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline u128 pack(f32 x, f32 y, f32 z, f32 w)
{
    VectorWords xy = (VectorWords)packWords(x, y);
    VectorWords zw = (VectorWords)packWords(z, w);
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: a Lane with constant fields. For each of them the compiler takes a new place on the stack. */
struct FixedLane {
    Vector *const vector;
    const s32 index;

    FixedLane(Vector *from, s32 number) : vector(from), index(number) {}
    operator f32() const { return numberOf(*vector, index); }
    void operator=(f32 value) const { *vector = asVector(simd_Vector_with(bits(*vector), index, value)); }
};

static inline FixedLane laneOf(Vector &v, s32 index) { return FixedLane(&v, index); }

/* matching device: numberOf through a copy in memory. */
static inline f32 numberInCopy(Vector v, s32 index) { return laneOf(v, index); }

/* ---- Turns and places ---- */

/* In a product a * b of two matrices a point is moved by b first, then by a. */
/* matching device: the rows of a matrix, copied one by one. */
struct MatrixRows {
    s128 row[4];

    MatrixRows() {}
    MatrixRows &operator=(const Matrix &m)
    {
        row[0] = (s128)m.row[0];
        row[1] = (s128)m.row[1];
        row[2] = (s128)m.row[2];
        row[3] = (s128)m.row[3];
        return *this;
    }
};

/* The same as a macro, so that the compiler sees every row as an offset from the weapon. */
#define COPY_ROWS(to, from) \
    do { \
        (s128 &)(to).row[0] = (const s128 &)(from).row[0]; \
        (s128 &)(to).row[1] = (const s128 &)(from).row[1]; \
        (s128 &)(to).row[2] = (const s128 &)(from).row[2]; \
        (s128 &)(to).row[3] = (const s128 &)(from).row[3]; \
    } while (0)

static inline Vector transform(const MatrixRows &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, asVector(m.row[0]), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, asVector(m.row[1]), v, 2, v);
    r = __builtin_mips5900_vmaddbc(15, r, asVector(m.row[2]), v, 4, v);
    return __builtin_mips5900_vmaddbc(15, r, asVector(m.row[3]), v, 8, v);
}

/* matching device: a translation is made in rows with the types of the operations that make them, and copied into plain 128-bit
 * numbers. */
struct TranslationRows {
    VectorWords x;
    VectorHalves y;
    VectorWords z;
    Vector position;

    TranslationRows() {}
    TranslationRows(const TranslationRows &other) { *this = other; }
    TranslationRows &operator=(const TranslationRows &other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        position = other.position;
        return *this;
    }
};

struct Translation {
    u128 x, y, z, position;

    Translation(const TranslationRows &rows) { *(TranslationRows *)this = rows; }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

extern "C" void Matrix_construct(void *);              /* the constructor of Matrix; it does nothing */

/* A place without a turn, as the one or the other struct. */
template <typename Rows>
static inline Rows makeTranslation(Vector place) __attribute__((always_inline));

template <typename Rows>
static inline Rows makeTranslation(Vector place)
{
    TranslationRows m;
    Matrix_construct(&m);
    /* The rows (1, 0, 0, 0), (0, 1, 0, 0) and (0, 0, 1, 0) are made out of vf0. */
    Vector w;
    w = __builtin_mips5900_vmove(7, place, w);
    w = __builtin_mips5900_vmove(8, vf0, w);
    VectorHalves none = (VectorHalves)(s128)0;
    VectorHalves half = __builtin_mips5900_pcpyud(none, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    VectorHalves y = __builtin_mips5900_pcpyud(half, none);
    VectorWords x = __builtin_mips5900_prot3w((VectorWords)y);
    VectorWords z = __builtin_mips5900_prot3w(x);
    m.position = w;
    m.x = x;
    m.y = y;
    m.z = z;
    return Rows(m);
}

static inline Translation translation(Vector place) { return makeTranslation<Translation>(place); }
static inline TranslationRows translationRows(Vector place) { return makeTranslation<TranslationRows>(place); }

/* The same as rotationY of vector.h.
 * matching device: the first row comes from a call, as the others do. */
static inline Matrix turnAroundY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = simd_Vector_make(c, 0.0f, -s, 0.0f);
    u128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* Turns around the z axis and around the x axis.
 * matching device: the first row is packed in place, before the calls that make the others. */
static inline Matrix rotationZ(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = pack(c, s, 0.0f, 0.0f);
    u128 y = simd_Vector_make(-s, c, 0.0f, 0.0f);
    u128 z = simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

static inline Matrix rotationX(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = pack(1.0f, 0.0f, 0.0f, 0.0f);
    u128 y = simd_Vector_make(0.0f, c, s, 0.0f);
    u128 z = simd_Vector_make(0.0f, -s, c, 0.0f);
    u128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* The matrix that makes something so many times as large. */
static inline Matrix scaling(f32 factor)
{
    Matrix m;
    return Matrix(*matrix_setScaling(&m, simd_Vector_make(factor, factor, factor, 0.0f)));
}

/* The same in a matrix that is there already. */
static inline Matrix *scaleInto(Matrix *m, f32 factor)
{
    Matrix_construct(m);
    return matrix_setScaling(m, simd_Vector_make(factor, factor, factor, 0.0f));
}

/* A quaternion as a matrix. */
static inline Matrix rotation(Vector quaternion)
{
    Matrix m;
    return Matrix(*Matrix_fromQuaternion(&m, quaternion));
}

static inline Vector negate(Vector v)
{
    Vector zero = __builtin_mips5900_vsub(15, vf0, vf0, vf0);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* matching device: a Matrix whose rows are copied one by one. */
struct RowMatrix : MatrixRows {
    RowMatrix() { Matrix_construct(this); }
    RowMatrix(const RowMatrix &other) { *this = other; }
    RowMatrix &operator=(const RowMatrix &other)
    {
        row[0] = other.row[0];
        row[1] = other.row[1];
        row[2] = other.row[2];
        row[3] = other.row[3];
        return *this;
    }
    operator const Matrix &() const { return *(const Matrix *)this; }
};

static inline RowMatrix operator*(const RowMatrix &a, const Matrix &b)
{
    RowMatrix product;
    Matrix_multiply((Matrix *)&product, (const Matrix *)&a, &b);
    return product;
}

static inline RowMatrix operator*(const RowMatrix &a, const RowMatrix &b) { return a * (const Matrix &)b; }

static inline RowMatrix rowRotation(Vector quaternion)
{
    RowMatrix m;
    return RowMatrix(*(RowMatrix *)Matrix_fromQuaternion((Matrix *)&m, quaternion));
}

/* The turn around an axis by twice this angle. */
static inline RowMatrix rotationAround(u128 axis, f32 half)
{
    RowMatrix m;
    f32 s = fastSin(half);
    Vector part = scale((Vector)axis, s);
    m = rowRotation(simd_withW(part, fastCos(half)));
    return RowMatrix(m);
}

static inline RowMatrix rowScaling(f32 factor)
{
    RowMatrix m;
    return RowMatrix(*(RowMatrix *)matrix_setScaling((Matrix *)&m, simd_Vector_make(factor, factor, factor, 0.0f)));
}

/* The vector (y, z, x, w). */
static inline s128 rotate(s128 v) { return (s128)__builtin_mips5900_prot3w((VectorWords)v); }

static inline RowMatrix rowTranslation(Vector place)
{
    RowMatrix m;
    Vector w = __builtin_mips5900_vmove(7, place, w);
    w = __builtin_mips5900_vmove(8, vf0, w);
    VectorHalves none = (VectorHalves)(s128)0;
    VectorHalves half = __builtin_mips5900_pcpyud(none, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    s128 y = (s128)__builtin_mips5900_pcpyud(half, none);
    m.row[3] = (s128)w;
    m.row[1] = y;
    m.row[0] = rotate(m.row[1]);
    m.row[2] = rotate(m.row[0]);
    return RowMatrix(m);
}

/* v with another w. */
static inline u128 withW(Vector v, f32 w)
{
    VectorWords high;
    asm("ppacw %0,%1,%2" : "=r"(high) : "r"(w), "r"(v));
    return (u128)__builtin_mips5900_pcpyld((VectorHalves)__builtin_mips5900_prot3w(high), (VectorHalves)v);
}

/* v with 1 as its w. */
static inline Vector asPoint(Vector v) { return (Vector)withW(v, 1.0f); }

/* matching device: subtract and scale with the result in a register of its own. */
static inline Vector difference(Vector a, Vector b)
{
    Vector r;
    r = __builtin_mips5900_vsub(15, a, b, r);
    return r;
}

static inline Vector scaledCopy(Vector v, f32 factor)
{
    Vector r;
    r = __builtin_mips5900_vmulf(15, v, factor, r);
    return r;
}

/* matching device: vectors as packed words, for ThrownStone. */
static inline VectorWords wordsWithY(VectorWords v, f32 y)
{
    VectorWords high = (VectorWords)__builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)v);
    VectorWords low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return (VectorWords)__builtin_mips5900_pcpyld((VectorHalves)high, (VectorHalves)low);
}

static inline Vector normalizeCopy(const Vector &from)
{
    Vector v = from;
    return normalize(v);
}

static inline Vector scaleBy(Vector v, f32 factor)
{
    return __builtin_mips5900_vmulf(15, v, factor, __builtin_mips5900_vpromotef(factor));
}

static inline bool has(s32 set, s32 bit) { return (set & bit) != 0; }

/* The turn around an axis by twice this angle, as a quaternion. */
static inline Vector halfTurn(u128 axis, f32 half)
{
    f32 s = fastSin(half);
    return simd_withW(scaleBy((Vector)axis, s), fastCos(half));
}

/* Turns around x, y and z, as a quaternion. */
static inline Vector turnByAngles(Vector angles)
{
    Vector x = halfTurn(simd_Vector_make(1.0f, 0.0f, 0.0f, 0.0f), simd_getX(angles) * 0.5f);
    Vector y = halfTurn(simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f), simd_getY(bits(angles)) * 0.5f);
    Vector z = halfTurn(simd_Vector_make(0.0f, 0.0f, 1.0f, 0.0f), simd_getZ(angles) * 0.5f);
    return simd_multiplyQuaternions(simd_multiplyQuaternions(z, y), x);
}

/* The unit matrix, and a place without a turn as a Matrix. */
static inline Matrix noTurn()
{
    Matrix m;
    u128 none = 0;
    u128 w = (u128)__builtin_mips5900_pcpyud((VectorHalves)none, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    m.row[3] = w;
    u128 y = (u128)__builtin_mips5900_pcpyud((VectorHalves)w, (VectorHalves)none);
    m.row[1] = y;
    u128 x = (u128)__builtin_mips5900_prot3w((VectorWords)y);
    m.row[0] = x;
    u128 z = (u128)__builtin_mips5900_prot3w((VectorWords)x);
    m.row[2] = z;
    return Matrix(m);
}

static inline Matrix plainTranslation(Vector place)
{
    Matrix m;
    Vector v;
    v = __builtin_mips5900_vmove(7, place, v);
    v = __builtin_mips5900_vmove(8, vf0, v);
    u128 none = 0;
    u128 w = (u128)__builtin_mips5900_pcpyud((VectorHalves)none, (VectorHalves)__builtin_mips5900_prot3w((VectorWords)vf0));
    m.row[3] = (u128)v;
    u128 y = (u128)__builtin_mips5900_pcpyud((VectorHalves)w, (VectorHalves)none);
    m.row[1] = y;
    u128 x = (u128)__builtin_mips5900_prot3w((VectorWords)y);
    m.row[0] = x;
    u128 z = (u128)__builtin_mips5900_prot3w((VectorWords)x);
    m.row[2] = z;
    return Matrix(m);
}

/* matching device: a matrix without a constructor. */
union Matrix4 { s128 row[4]; Vector vectors[4]; };
extern "C" void Matrix_setRows(Matrix4 *out, s128 x, s128 y, s128 z, s128 position);   /* a matrix from its rows */

/* matching device: withW and getX with other packing. */
static inline s128 packedWithW(s128 v, f32 w)
{
    return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v);
}

static inline f32 firstOf(Vector v)
{
    f32 x;
    register s128 lanes asm("t6") = (s128)v;
    asm("sll %0,%1,0" : "=r"(x) : "r"(lanes));
    return x;
}

/* A random number that all versions take from the shared function. */
static inline f32 randomBetween(f32 low, f32 high) { return Random_float(&gameRandom, low, high); }

/* Lets the guards of "Mesal Gear Solid" hear something, if nothing louder is heard already. */
static inline void makeNoise(Vector place, s32 priority)
{
    if (D_00693E90.priority < priority) {
        D_00693E90.position = (u128)place;
        D_00693E90.priority = priority;
    }
}

/* matching device: the same as normalize, but the result stays in the register of v. */
static inline Vector normalizeInPlace(Vector v)
{
    Vector r = __builtin_mips5900_vmul(15, v, v, v);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* The same for a quaternion, with all four numbers. */
static inline Vector normalizeQuaternion(Vector v)
{
    Vector r = __builtin_mips5900_vmul(15, v, v, v);
    r = __builtin_mips5900_vmaddbc(15,
        __builtin_mips5900_vmaddbc(15,
            __builtin_mips5900_vmaddbc(15, __builtin_mips5900_vmulbc(15, vf0, r, 1, r), vf0, r, 2, r),
            vf0, r, 4, r),
        vf0, r, 8, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 8));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* The shortest turn from one direction to another, both of length 1, as a quaternion. */
static inline Vector turnBetween(Vector from, Vector to)
{
    /* matching device: dotVec, with the sum in a register of its own. */
    Vector sum;
    sum = __builtin_mips5900_vmul(15, from, to, sum);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 s = getX(sum) + 1.0f;
    f32 twice = __builtin_sqrtf(s + s);
    Vector axis = scale(cross(from, to), 1.0f / twice);
    return simd_withW(axis, twice * 0.5f);
}

/* ---- The model of a weapon ---- */

/* The list of models that all weapons are in. */
static inline SceneLayer *defaultLayer()
{
    return SceneManager_find(getSceneManager(), TextCopy("default"));
}

#endif
