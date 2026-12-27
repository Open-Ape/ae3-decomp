/* matching device: -mvu0-use-vf1-vf31 enables the EE vector operations. */
#include "common.h"

typedef float Vec __attribute__((vector_size(16)));
typedef int Words __attribute__((vector_size(16)));
typedef long Pair __attribute__((mode(V2DI)));

/* matching device: vf0 supplies the constant vector (0, 0, 0, 1). */
register Vec unit asm("vf0");

static inline Vec add(Vec a, Vec b)
{
    return __builtin_mips5900_vadd(15, a, b, a);
}

static inline Vec sub(Vec a, Vec b)
{
    return __builtin_mips5900_vsub(15, a, b, a);
}

static inline Vec scale(Vec v, f32 f)
{
    return __builtin_mips5900_vmulf(15, v, f, v);
}

static inline Vec dot3(Vec a, Vec b)
{
    /* matching device: keep the squared length in vf2 until normalization. */
    register Vec d asm("vf2") = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 getX(Vec v)
{
    f32 x;
    /* matching device: extract the low word without a conversion. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(Vec v)
{
    return getX((Vec)__builtin_mips5900_prot3w((Words)v));
}

static inline Vec setY(Vec v, f32 y)
{
    Words lo;
    /* matching device: interleave the new Y word with the original X. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (Vec)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* Layout inferred from the query results, contact stride and vector updates. */
struct Hit {
    Vec point, normal;
    s32 fields[2], index;
    u8 hit;
};

static inline u128 pack(f32 x, f32 y)
{
    u128 r;
    /* matching device: pack the two scalar words directly. */
    asm("ppacw %0,%1,%2" : "=r"(r) : "r"(y), "r"(x));
    return r;
}

static inline Vec vertical(f32 y)
{
    u128 hi = pack(0.0f, 0.0f);
    u128 lo = pack(0.0f, y);
    return (Vec)__builtin_mips5900_ppacw((Words)hi, (Words)lo);
}

static inline u128 setPackedY(u128 v, f32 y)
{
    Words lo;
    /* matching device: keep the packed value in a general register for the Y insert. */
    asm("pextlw %0,%1,%2" : "=r"(lo) : "r"(y), "r"(v));
    Pair hi = __builtin_mips5900_pcpyud((Pair)v, (Pair)v);
    return (u128)__builtin_mips5900_pcpyld(hi, (Pair)lo);
}

/* matching device: convert each packed row inline to preserve the matrix store order. */
static inline Vec rowVector(u128 a) { return (Vec)a; }

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    Words xy;
    u128 zw;
    /* matching device: interleave the first two components. */
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    /* matching device: interleave the remaining components. */
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((Words)zw, xy);
}

struct Vec4 {
    u128 q;
};

struct Matrix {
    Vec4 r[4];
};

extern "C" {
void Matrix_construct(void *);
s128 simd_Vector_make(f32, f32, f32, f32);
f32 fastSin(f32);
f32 fastCos(f32);
}

static inline void RotY(f32 a, Matrix &m, Matrix &copy)
{
    Matrix_construct(&m);
    f32 s = fastSin(a);
    f32 c = fastCos(a);
    u128 r0 = MakeVec4(c, 0.0f, -s, 0.0f);
    u128 r1 = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    u128 r2 = simd_Vector_make(s, 0.0f, c, 0.0f);
    u128 r3 = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.r[0].q = r0;
    m.r[1].q = r1;
    m.r[2].q = r2;
    m.r[3].q = r3;
    copy = m;
}

static inline Vec transform(const Matrix &m, Vec dir)
{
    Vec t = __builtin_mips5900_vmulbc(15, rowVector(m.r[0].q), dir, 1, dir);
    t = __builtin_mips5900_vmaddbc(15, t, rowVector(m.r[1].q), dir, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, rowVector(m.r[2].q), dir, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, rowVector(m.r[3].q), dir, 8, dir);
}

static inline Vec normalize(Vec v)
{
    /* matching device: keep the squared length in vf2 until normalization. */
    register Vec d asm("vf2") = dot3(v, v);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1));
    return scale(v, inv);
}

/* Inferred from the position, velocity and contact fields updated together. */
struct Mover {
    u8 pad[0x10];
    f32 time, duration;
    u8 pad18[8];
    Vec pos, target, start;
    f32 heightTime, heightDuration;
    u8 pad58[4];
    f32 height, targetHeight, startHeight;
    u8 pad68[0xE0 - 0x68];
    Vec facing;
    u8 padF0[0x200 - 0xF0];
    f32 velTime, velDuration;
    u8 pad208[8];
    Vec velocity, targetVel, startVel;
    f32 speedTime, speedDuration;
    u8 pad248[4];
    f32 speed, targetSpeed, startSpeed;
    u8 pad258[0x310 - 0x258];
    Vec origin;
    u8 pad320[0x18];
    s32 material;
    u8 pad33C[0x45C - 0x33C];
    f32 elapsed;
    u8 pad460[0x16];
    u8 disabled;
    Vec position() const { return setY(pos, height); }
};

extern "C" {
s32 PlayerBody_isInAir(Mover *);
f32 PlayerBody_getFlatSpeed(Mover *);
f32 PlayerBody_getLeftLength(Mover *);
void LineHit_construct(Hit *, Vec, Vec, s32, s32, u8);
void Heading_turnTo(Vec *, s128, f32);
Vec Vector_withHeight(Vec, f32);
f32 simd_getY(u128);
}

/* matching device: stage the two angle pairs in adjacent aligned slots. */
struct Angles {
    f32 probe[2] __attribute__((aligned(16)));
    f32 turn[2] __attribute__((aligned(16)));
    f32 temp[2] __attribute__((aligned(16)));
};

extern "C" s32 PlayerBody_turnToEdge(Mover *self)
{
    if (!PlayerBody_isInAir(self) && PlayerBody_getFlatSpeed(self) < 60.0f &&
        PlayerBody_getLeftLength(self) < 0.95f && self->elapsed >= 0.1f) {
        s32 solid = (self->material ^ 1) & 1;
        /* matching device: keep the byte test after extracting the material flag. */
        asm("" : "+r"(solid));
        if ((u8)solid && !self->disabled) {
            Angles angles;
            angles.turn[0] = -1.57079613f;
            angles.turn[1] = 1.57079613f;
            angles.temp[0] = -2.61799335f;
            angles.temp[1] = 2.61799335f;
            __builtin_memcpy(angles.probe, angles.turn, 8);
            __builtin_memcpy(angles.turn, angles.temp, 8);
            Matrix first, second;
            Hit ground;
            f32 yaw = 3.1415923f;
            for (s32 i = 0; i < 2; ++i) {
                RotY(angles.probe[i], second, first);
                Vec side = transform(first, scale(self->facing, 8.0f));
                Vec top = add(add(self->position(), side), vertical(7.0f));
                Vec bottom = add(top, vertical(-11.0f));
                LineHit_construct(&ground, top, bottom, 0, 0, 0);
                if (ground.hit) {
                    yaw = angles.turn[i];
                    break;
                }
            }
            Vec offset = setY(sub(self->position(), self->origin), 0.0f);
            Vec delta = setY(scale(normalize(offset), 2.5f), 0.0f);
            self->pos = add(self->pos, setY(delta, 0.0f));
            self->target = self->start = self->pos = Vector_withHeight(self->pos, 0.0f);
            self->time = self->duration = 0.0f;
            f32 height = self->height + getY(delta);
            self->targetHeight = self->startHeight = self->height = height;
            self->heightTime = self->heightDuration = 0.0f;

            self->targetVel = self->startVel = self->velocity = (Vec)setPackedY(0, 0.0f);
            self->velTime = self->velDuration = 0.0f;
            f32 speed = simd_getY(0);
            self->targetSpeed = self->startSpeed = self->speed = speed;
            self->speedTime = self->speedDuration = 0.0f;

            RotY(yaw, first, second);
            Vec dir = transform(second, self->facing);
            Heading_turnTo(&self->facing, (s128)dir, 20.9439468f);
            return 1;
        }
    }
    return 0;
}
