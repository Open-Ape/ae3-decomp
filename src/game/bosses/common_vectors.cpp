/*
 * What all bosses share, part 2: where the player is put, directions between things, and turning toward something.
 * Directions are vectors of length 1. Angles are radians about the Y axis unless something else is said.
 */
/* The calculations use the vector type of the compiler, see include/game/types.h. */
#define SIMD_VECTOR_AS_FLOATS
#include "game/bosses/boss_common.h"
#include "game/bosses/boss_vu.h"
#include "m2c_ee_packed.h"

struct PlayerPart;

/* The player, as far as the bosses use it. */
struct Player {
    virtual void unknown_00();
    virtual void unknown_04();
    virtual PlayerPart *query(u128 part);                   /* 0x08 */
    virtual s32 getMatrix(u128 point, WorldMatrix *out);    /* 0x0C */
    u8 pad04[0x30 - 0x04];
    simd::Vector position;                                  /* 0x30 */
};

/* The part "force" of the player. */
struct PlayerPart {
    virtual void push(const WorldMatrix &translation, s32 mode); /* 0x00 */
};

extern "C" {
extern const u128 D_006B98F0;               /* "force" */
extern const u128 D_006B9900;               /* "base" */
extern f32 game_pictureTime;                      /* seconds per frame */
extern u8 gameRandom[];                     /* the random numbers */
extern s8 boss_silentSoundMade;
extern boss_Sound boss_silentSound;

Player *getPlayer(void);
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
s32 Random_int(void *random, s32 low, s32 high); /* a number from low to high - 1 */
f32 fastAtan(f32 x);                   /* arc tangent */
u128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w); /* the four numbers as a vector */
u128 simd_withW(u128 v, f32 w);          /* the vector with another w */
void boss_Matrix_construct(WorldMatrix *self, u128 x, u128 y, u128 z, u128 w);
WorldMatrix *Matrix_fromQuaternion(void *out, u128 quaternion); /* its matrix */
u128 Quaternion_slerp(const u128 *a, const u128 *b, f32 share); /* a quaternion between two others */
u128 cameras_getEye(void);                   /* the position of the camera */
void boss_Sound_construct(boss_Sound *sound);      /* the constructor */
void boss_destroySilentSound(void);
s32 atexit(void (*function)(void));
}


/* matrix * vector */
static inline VuFloats transformed(const WorldMatrix &m, VuFloats p)
{
    VuFloats t = p;
    t = __builtin_mips5900_vmulbc(15, (VuFloats)m.row[0].q, p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, (VuFloats)m.row[1].q, p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, (VuFloats)m.row[2].q, p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, (VuFloats)m.row[3].q, p, 8, t);
}

/* A translation; its rows are quadwords, which orders the stores as in the game. */
struct PlainMatrix {
    u128 x, y, z, w;
    PlainMatrix() { Matrix_construct(this); }
};

static inline PlainMatrix plainTranslation(VuFloats t)
{
    PlainMatrix m;
    VuFloats w;
    w = __builtin_mips5900_vmove(7, t, w);
    w = __builtin_mips5900_vmove(8, vuUnitW, w);
    VuDoublewords zero = (VuDoublewords)(__int128_t)0;
    u128 last = bits(__builtin_mips5900_pcpyud(zero, (VuDoublewords)__builtin_mips5900_prot3w((VuWords)vuUnitW)));
    u128 y = bits(__builtin_mips5900_pcpyud((VuDoublewords)last, zero));
    u128 x = bits(__builtin_mips5900_prot3w((VuWords)y));
    u128 z = bits(__builtin_mips5900_prot3w((VuWords)x));
    m.w = (u128)w;
    m.x = x;
    m.y = y;
    m.z = z;
    return PlainMatrix(m);
}

extern "C" {

/* Pushes the player to a point, through the part of the player that takes forces. */
void boss_pushPlayerTo(u128 point)
{
    Player *player = getPlayer();
    VuFloats delta = difference((VuFloats)point, player->position);
    const PlainMatrix &translation = plainTranslation(delta);
    player->query(D_006B98F0)->push((const WorldMatrix &)translation, 1);
}

void boss_placePlayer__rows(TranslationRows place, u8 release) asm("boss_placePlayer"); /* in common/no_strict_aliasing */

/* Puts the player at a position, looking along the Z axis. */
void boss_placePlayerAt(u128 position, u8 release)
{
    boss_placePlayer__rows(translationRows(position), release);
}

/* matching device: pack the lanes with the low pair in t5, where both vectors of boss_getForward share it. */
static inline VuWords packForward(f32 x, f32 y, f32 z, f32 w)
{
    register VuWords xy asm("t5");
    VuWords zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

/* matching device: the same with the high pair in t7. */
static inline VuWords packLastRow(f32 x, f32 y, f32 z, f32 w)
{
    register VuWords xy asm("t5");
    register VuWords zw asm("t7");
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return __builtin_mips5900_ppacw(zw, xy);
}

struct ForwardMatrix {
    VuFloats row[4];
    ForwardMatrix(const ForwardMatrix &m)
    {
        /* matching device: the last row passes through t4. */
        register VuWords last asm("t4");
        row[0] = m.row[0];
        VuFloats y = m.row[1];
        row[2] = m.row[2];
        row[1] = y;
        last = (VuWords)m.row[3];
        row[3] = (VuFloats)last;
    }
};

/* Where the Z axis of a matrix points. */
VuFloats boss_getForward(const ForwardMatrix *matrix)
{
    ForwardMatrix m(*matrix);
    m.row[3] = (VuFloats)packLastRow(0.0f, 0.0f, 0.0f, 1.0f);
    VuFloats forward = (VuFloats)packForward(0.0f, 0.0f, 1.0f, 0.0f);
    VuFloats t, o;
    t = __builtin_mips5900_vmulbc(15, m.row[0], forward, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[1], forward, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, m.row[2], forward, 4, t);
    o = __builtin_mips5900_vmaddbc(15, t, m.row[3], forward, 8, o);
    return normalized(o);
}

/* In units, height included. */
f32 boss_getDistanceToPlayer(simd::Vector point)
{
    VuFloats d = difference(point, getPlayer()->position);
    return __builtin_sqrtf(lowFloat(dot(d, d)));
}

/* Where the player looks. */
simd::Vector boss_getPlayerDirection(void)
{
    WorldMatrix m;
    Matrix_construct(&m);
    getPlayer()->getMatrix(D_006B9900, &m);
    return normalized(transformed(m, (VuFloats)packVector(0.0f, 0.0f, 1.0f, 0.0f)));
}

/* From a point to the player, level. */
simd::Vector boss_getDirectionToPlayer(u128 from)
{
    return (simd::Vector)boss_getDirection(from, (u128)getPlayer()->position);
}

/* The vector with another number in one lane. */
static inline u128 withLane(u128 v, s32 lane, s32 value)
{
    VuDoublewords mask, word;
    s32 shift = 16 - lane * 4;

    mask = (VuDoublewords)(u128)0xFFFFFFFF;
    /* matching device: only the low 32 bits of the value are defined. */
    asm("pand %0,%1,%2" : "=&r"(word) : "r"(value), "r"(mask));
    /* matching device: rotate value and mask into the lane. */
    asm("nop\n\tnop\n\tnop\n\tmtsab %2,0\n\tqfsrv %0,%0,%0\n\tqfsrv %1,%1,%1" : "+r"(word), "+r"(mask) : "r"(shift));
    mask = __builtin_mips5900_pnor(mask, (VuDoublewords)(u128)0);
    return bits(__builtin_mips5900_por(__builtin_mips5900_pand((VuDoublewords)v, mask), word));
}

/* From one point to another, level: without the difference in height. */
u128 boss_getDirection(u128 from, u128 to)
{
    u128 d = bits(__builtin_mips5900_vsub(15, (VuFloats)to, (VuFloats)from, (VuFloats)from));
    /* matching device: form the vector address in t7. */
    register u128 *address asm("t7") = &d;
    LaneOf y = { address, 1 };
    u128 level = withLane(d, y.lane, 0);
    *y.vector = level;
    return bits(normalized((VuFloats)level));
}

static inline u128 withY(u128 v, f32 y)
{
    VuWords t;
    asm("pextlw %0,%1,%2" : "=r"(t) : "r"(y), "0"((VuWords)v));
    return bits(__builtin_mips5900_pcpyld(__builtin_mips5900_pcpyud((VuDoublewords)v, (VuDoublewords)v), (VuDoublewords)t));
}

static inline VuWords withW(VuWords v, f32 w)
{
    VuWords t;
    asm("ppacw %0,%1,%2" : "=r"(t) : "r"(w), "r"(v));
    t = __builtin_mips5900_prot3w(t);
    return (VuWords)__builtin_mips5900_pcpyld((VuDoublewords)t, (VuDoublewords)v);
}

static inline VuFloats normalizedInPlace(VuFloats v)
{
    VuFloats d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, d, 1));
    d = __builtin_mips5900_vmulf(15, v, inverse, d);
    return d;
}

/* At right angles to both, length 1. */
static inline VuFloats crossDirection(VuFloats a, VuFloats b)
{
    VuFloats v = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return normalizedInPlace((VuFloats)withW((VuWords)v, 0.0f));
}

/* The rotation of something that looks along a direction and does not lean to a side. */
WorldMatrix boss_makeLookMatrix(VuFloats direction)
{
    WorldMatrix out;
    VuFloats up = floats(withY(0, 1.0f));
    u128 x = bits(crossDirection(up, direction));
    u128 y = bits(crossDirection(direction, floats(x)));
    VuFloats z = crossDirection(floats(x), floats(y));
    boss_Matrix_construct(&out, x, y, bits(z), bits(packVector(0, 0, 0, 1)));
    return out;
}

u128 boss_getTranslation(WorldMatrix m)
{
    return m.row[3].q;
}

/* Does not look at the matrix: nothing that uses it is scaled. */
VuWords boss_getScale(const WorldMatrix *m)
{
    WorldMatrix copy = *m;
    return packVector(1.0f, 1.0f, 1.0f, 0.0f);
}

/* 0 at low and below, 1 at high and above. */
f32 boss_getFraction(f32 value, f32 low, f32 high)
{
    return (((value - low) / (high - low)) >? 0.0f) <? 1.0f;
}

/* matching device: the clamp of a number as single instructions. */
static inline f32 smaller(f32 a, f32 b)
{
    f32 r;
    asm("min.s %0,%1,%2" : "=f"(r) : "f"(a), "f"(b));
    return r;
}

/* How badly a boss is hurt: the level of its share of energy (1.0 = unhurt) in a row of boss_hpTbl, from 0 to count - 1.
 * The bosses use it to pick a row of boss_mode_select. */
s32 boss_getHpLevel(s32 row, s32 count, f32 share)
{
    /* matching device: keep the incoming row live until the clamp. */
    asm("" : "+r"(row));
    /* matching device: reuse f0 for the two limits. */
    register f32 zero asm("$f0") = 0.0f;
    /* matching device: clamp in place. */
    asm("max.s %0,%0,%1" : "+f"(share) : "f"(zero));
    f32 one = 1.0f;
    /* matching device: load the upper limit before the arguments move. */
    asm volatile("" : : "f"(one));
    s32 level = boss_FloatTable_findLevel(boss_hpTable, row, smaller(share, one));
    if (!(level < count))
        level = count - 1;
    return level;
}

/* The level of the distance of two points in a row of boss_distance: 0 is far away. */
s32 boss_getDistanceLevel(simd::Vector a, simd::Vector b, s32 row)
{
    const VuFloats &d = difference(a, b);
    return boss_FloatTable_findLevel(boss_distanceTable, row, __builtin_sqrtf(lowFloat(dot(d, d))));

}

/* Moves a direction toward another one: rate is the share of the difference per second. */
simd::Vector boss_blendDirection(simd::Vector from, simd::Vector to, f32 rate)
{
    VuFloats d = difference(to, from);
    d = __builtin_mips5900_vmulf(15, d, rate, d);
    d = __builtin_mips5900_vmulf(15, d, game_pictureTime, d);
    d = __builtin_mips5900_vadd(15, d, from, d);
    return normalized(d);
}

}

struct MatrixRow {
    u128 q;
    MatrixRow() {}
};

/* The matrix class of the game; its constructor (Matrix_construct) does nothing. */
struct Matrix {
    MatrixRow row[4];
    Matrix();
};

/* The rotation about the Y axis. */
static inline Matrix rotationAboutY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    u128 x = bits(packVector(c, 0.0f, -s, 0.0f)), y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f),
         z = simd_Vector_make(s, 0.0f, c, 0.0f), w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0].q = x;
    m.row[1].q = y;
    m.row[2].q = z;
    m.row[3].q = w;
    return Matrix(m);
}

static inline VuFloats operator*(const Matrix &m, VuFloats p)
{
    VuFloats t = p;
    t = __builtin_mips5900_vmulbc(15, floats(m.row[0].q), p, 1, t);
    t = __builtin_mips5900_vmaddbc(15, t, floats(m.row[1].q), p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, floats(m.row[2].q), p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, floats(m.row[3].q), p, 8, t);
}

extern "C" {

/* Turns a direction toward a target at a speed in radians per second. It can turn past the target by up to one step. */
u128 boss_rotateToward(u128 direction, u128 target, f32 speed)
{
    f32 left = boss_getAngleBetween(direction, target);
    speed *= game_pictureTime;
    if (left > 0.0f) {
        Matrix m = rotationAboutY(speed);
        direction = bits(m * floats(direction));
    } else {
        Matrix m = rotationAboutY(-speed);
        direction = bits(m * floats(direction));
    }
    return bits(normalized(floats(direction)));
}

}

struct TurnMatrix {
    VuFloats row[4];
    TurnMatrix() { Matrix_construct(this); }
    TurnMatrix(const TurnMatrix &m) { row[0] = m.row[0]; row[1] = m.row[1]; row[2] = m.row[2]; row[3] = m.row[3]; }
    TurnMatrix &operator=(const TurnMatrix &m)
    {
        row[0] = m.row[0];
        row[1] = m.row[1];
        row[2] = m.row[2];
        row[3] = m.row[3];
        return *this;
    }
};

static inline TurnMatrix quaternionMatrix(u128 q)
{
    TurnMatrix m;
    return TurnMatrix(*(TurnMatrix *)Matrix_fromQuaternion(&m, q));
}

static inline VuFloats cross(VuFloats a, VuFloats b)
{
    VuFloats product = __builtin_mips5900_vopmula(a, b);
    return __builtin_mips5900_vopmsub(product, b, a);
}

static inline VuFloats operator*(const TurnMatrix &m, VuFloats p)
{
    return transformed((const WorldMatrix &)m, p);
}

/* The quaternion that turns one direction into another. */
static inline u128 arc(VuFloats from, VuFloats to)
{
    f32 s = lowFloat(dot(from, to)) + 1.0f;
    s = __builtin_sqrtf(s + s);
    VuFloats axis = cross(from, to);
    axis = __builtin_mips5900_vmulf(15, axis, 1.0f / s, axis);
    return simd_withW((u128)axis, s * 0.5f);
}

extern "C" {

/* A direction between two others on the shortest way: share 0 is the first, 1 the second. */
simd::Vector boss_slerpDirection(u128 from, u128 to, f32 share)
{
    u128 full = arc((VuFloats)from, (VuFloats)to);
    u128 none = arc((VuFloats)from, (VuFloats)from);
    TurnMatrix m = quaternionMatrix(Quaternion_slerp(&none, &full, share));
    return normalized(m * (VuFloats)from);
}

/* Like boss_rotateToward, but it stops at the target. */
u128 boss_rotateTowardAndStop(u128 direction, u128 target, f32 speed)
{
    /* matching device: keep both factors in saved floating-point registers. */
    register f32 step asm("$f20") = speed;
    register f32 frame asm("$f21") = game_pictureTime;
    /* matching device: keep the load before the call. */
    asm("" : "+f"(frame));
    f32 left = boss_getAngleBetween(direction, target);
    /* matching device: retain the scale register across the call. */
    asm("" : "+f"(frame));
    step *= frame;
    f32 turn = __builtin_fabsf(left) <? step;
    if (left > 0.0f) {
        Matrix m = rotationAboutY(turn);
        direction = bits(m * floats(direction));
    } else {
        Matrix m = rotationAboutY(-turn);
        direction = bits(m * floats(direction));
    }
    return bits(normalized(floats(direction)));
}

static inline s64 isSame(u128 a, u128 b)
{
    typedef short VuHalves __attribute__((vector_size(16)));
    VuWords lanes = __builtin_mips5900_pceqw((VuWords)a, (VuWords)b);
    VuHalves packed = __builtin_mips5900_ppach((VuHalves)(__int128_t)0, (VuHalves)lanes);
    __int128_t wide = (__int128_t)packed;
    u64 flags = wide;
    u64 differ;
    /* matching device: invert the flags of the lanes without folding them into the test. */
    asm("nor %0,$0,%1" : "=r"(differ) : "r"(flags));
    s64 same = 0;
    if (differ == 0) {
        same = 1;
        /* matching device: the unused store keeps the test as a separate flag. */
        flags = 0;
    }
    return same;
}

static inline TurnMatrix rotationAbout(VuFloats axis, f32 angle)
{
    TurnMatrix m;
    f32 half = angle * 0.5f;
    VuFloats v = __builtin_mips5900_vmulf(15, axis, fastSin(half), axis);
    u128 q = simd_withW((u128)v, fastCos(half));
    m = quaternionMatrix(q);
    return TurnMatrix(m);
}

/* Turns a direction by an angle toward another one, also up and down. The axis is not made to length 1, so that the turn is
 * smaller than the angle when the two directions are close. */
simd::Vector boss_rotateByAngle(u128 from, u128 to, f32 angle)
{
    if (isSame(from, to))
        return (VuFloats)from;
    TurnMatrix m = rotationAbout(cross((VuFloats)from, (VuFloats)to), angle);
    return normalized(m * (VuFloats)from);
}

/* One lane of a vector: the vector's address and the lane number. */
struct Lane {
    const u128 *const vector;
    const s32 lane;
    Lane(const u128 *v, s32 i) : vector(v), lane(i) {}
    operator f32() const
    {
        u128 t;
        /* matching device: extract the selected lane with mtsab and qfsrv. */
        asm("nop\n\tnop\n\tnop\n\tmtsab %1,0\n\tqfsrv %0,$0,%2" : "=r"(t) : "r"(lane * 4), "r"(*vector));
        f32 f;
        asm("sll %0,%1,0" : "=r"(f) : "r"(t));
        return f;
    }
};

static inline Lane at(const u128 &v, s32 i) { return Lane(&v, i); }

/* matching device: drop the fraction within the floating point registers. */
static inline f32 truncated(f32 x)
{
    f32 r;
    asm("cvt.w.s %0,%1" : "=f"(r) : "f"(x));
    asm("cvt.s.w %0,%1" : "=f"(r) : "f"(r));
    return r;
}

static inline f32 remainder(f32 a, f32 b)
{
    return a - truncated(a / b) * b;
}

/* The same angle between -pi and pi. */
static inline f32 wrapAngle(f32 a)
{
    if (a < 0.0f)
        return remainder(a - 3.14159265359f, 6.28318530718f) + 3.14159265359f;
    return remainder(a + 3.14159265359f, 6.28318530718f) - 3.14159265359f;
}

/* The angle about Y from b to a, from -pi to pi. */
f32 boss_getAngleBetween(u128 a, u128 b)
{
    f32 first = boss_getAngle(at(a, 0), at(a, 2));
    f32 second = boss_getAngle(at(b, 0), at(b, 2));
    return wrapAngle(first - second);
}

/* The cosine of the angle between two vectors of any length: 1 in the same direction, -1 in the opposite one. */
f32 boss_getCosine(simd::Vector first, simd::Vector second)
{
    return lowFloat(dot(first, second)) / (__builtin_sqrtf(lowFloat(dot(first, first))) * __builtin_sqrtf(lowFloat(dot(second, second))));

}

u128 boss_getCameraPosition(void)
{
    return bits(floats(cameras_getEye()));
}

/* Picks one of up to five sounds at random, for a voice that does not always say the same. silence is the number of extra
 * chances for the sound that is not heard. */
boss_Sound *boss_pickSound(s32 silence, boss_Sound *a, boss_Sound *b, boss_Sound *c, boss_Sound *d, boss_Sound *e)
{
    /* A local static, written out because its names have no address yet. */
    if (!boss_silentSoundMade) {
        boss_Sound_construct(&boss_silentSound);
        boss_silentSoundMade = 1;
        atexit(boss_destroySilentSound);
    }

    boss_Sound *sounds[5] = { a, b, c, d, e };
    s32 count = 0;
    for (; count < 5; count++) {
        if (!sounds[count])
            break;
    }
    s32 pick = Random_int(gameRandom, 0, count + silence);
    if (pick >= count)
        return &boss_silentSound;
    return sounds[pick];
}

}
