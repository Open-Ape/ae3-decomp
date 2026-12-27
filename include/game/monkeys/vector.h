#ifndef GAME_MONKEYS_VECTOR_H
#define GAME_MONKEYS_VECTOR_H

#include "game/entity.h"
#include "m2c_ee_packed.h"

/*
 * Vectors and angles as the sources of the monkeys use them. The calculations run on the vector unit of the processor (VU0);
 * its register vf0 always holds (0, 0, 0, 1).
 */
register simd::Vector vf0 asm("vf0");

const f32 PI = 3.1415927f;
const f32 TWO_PI = 6.2831855f;
const f32 DEGREE = 0.017453292f;

static inline simd::Vector add(simd::Vector a, simd::Vector b) { return __builtin_mips5900_vadd(15, a, b, a); }
/* The same sum; the result takes the register of the second vector. */
static inline simd::Vector sum(simd::Vector a, simd::Vector b) { return __builtin_mips5900_vadd(15, a, b, b); }
static inline simd::Vector sub(simd::Vector a, simd::Vector b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline simd::Vector scale(simd::Vector a, f32 factor) { return __builtin_mips5900_vmulf(15, a, factor, a); }

/* (0, 1, 0, 0) */
static inline simd::Vector up()
{
    simd::Vector v;
    v = __builtin_mips5900_vsub(13, vf0, vf0, v);
    return __builtin_mips5900_vaddbc(2, vf0, vf0, 8, v);
}

/* The whole part of a number; the number never leaves the registers for floats. */
static inline f32 whole(f32 x)
{
    f32 n;
    asm("cvt.w.s %0,%1\n\tcvt.s.w %0,%0" : "=f"(n) : "f"(x));
    return n;
}

/* An angle between -PI and PI that leads to the same direction. */
static inline f32 wrapAngle(f32 angle)
{
    if (angle < 0.0f) {
        f32 n = angle - PI;
        return n - whole(n / TWO_PI) * TWO_PI + PI;
    }
    f32 n = angle + PI;
    return n - whole(n / TWO_PI) * TWO_PI - PI;
}

static inline f32 shortestTurn(f32 from, f32 to) { return wrapAngle(to - from); }

extern "C" {
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
}

/* A value between two others, slowly at the start and at the end. t goes from 0 to 1. */
static inline f32 ease(f32 from, f32 to, f32 t)
{
    f32 weight = (1.0f - fastCos(t * PI)) * 0.5f;
    return from * (1.0f - weight) + to * weight;
}


/* A matrix: right, up, forward, position. */
struct Matrix {
    u128 row[4];
};

extern "C" {
void Matrix_construct(Matrix *self);                                       /* its constructor: does nothing */
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);   /* a * b: first b, then a */
f32 Vector_dot(simd::Vector a, simd::Vector b);                      /* the dot product */
s128 simd_Vector_make(f32 x, f32 y, f32 z, f32 w);                         /* a vector of four numbers */
}

/* The first number of a vector. */
static inline f32 getX(u128 v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getX(simd::Vector v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* The same 128 bits as a number. The compiler takes a cast only behind a variable, not behind a call. */
static inline u128 bits(simd::Vector v) { return (u128)v; }

static inline f32 getY(u128 v)
{
    u128 turned = m2c_ee_prot3w(v);
    return getX(turned);
}

/* The same vector with another second number. */
static inline u128 withY(u128 v, f32 y)
{
    s128 low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), low);
}

/* Without its height. */
static inline simd::Vector flat(simd::Vector v)
{
    u128 level = withY((u128)v, 0.0f);
    return (simd::Vector)level;
}

/* The dot product; the sum is the first number of the result. */
static inline simd::Vector dot(simd::Vector a, simd::Vector b)
{
    simd::Vector d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 length(simd::Vector v) { return __builtin_sqrtf(Vector_dot(v, v)); }

static inline simd::Vector normalize(simd::Vector v)
{
    simd::Vector d = dot(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* The point p of a model or joint in the coordinates of the matrix. */
static inline simd::Vector transform(const Matrix &m, simd::Vector p)
{
    const simd::Vector *row = (const simd::Vector *)m.row;
    simd::Vector t = __builtin_mips5900_vmulbc(15, row[0], p, 1, row[0]);
    t = __builtin_mips5900_vmaddbc(15, t, row[1], p, 2, t);
    t = __builtin_mips5900_vmaddbc(15, t, row[2], p, 4, t);
    return __builtin_mips5900_vmaddbc(15, t, row[3], p, 8, t);
}

/* The larger of two whole numbers, with the instruction for packed numbers; and the low word of its result. */
static inline s32 maximum(s32 a, s32 b)
{
    s32 r;
    asm("pmaxw %0,%1,%2" : "=r"(r) : "r"(a), "r"(b));
    return r;
}
static inline s32 getWord(s32 packed)
{
    s32 r;
    asm("sll %0,%1,0" : "=r"(r) : "r"(packed));
    return r;
}

/* A random number between two others, from the generator of the game. */
extern "C" {
extern u8 gameRandom[];
f32 Random_nextFloat(void *generator);                                     /* between 0 and 1 */
f32 Random_float(void *generator, f32 low, f32 high);
s32 Random_int(void *generator, s32 low, s32 high);                  /* high is not included */
}
static inline f32 randomNumber(f32 low, f32 high) { return Random_float(gameRandom, low, high); }

#endif
