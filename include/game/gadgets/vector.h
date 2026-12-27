#ifndef GAME_GADGETS_VECTOR_H
#define GAME_GADGETS_VECTOR_H

/*
 * Calculations with vectors and matrices, as the gadgets use them. The EE does them on its vector unit (VU0): a source that
 * includes this file is compiled with -mvu0-use-vf1-vf31.
 *
 * A direction has 0 as its fourth number (w), a position has 1 or something unused. Lengths are in the units of the game,
 * angles in radians. y points up.
 */

#include "game/entity.h"
#include "game/player/vectors.h"

/* matching device: the original calls these small functions where the compiler would put their code in place of the call. */
#define NOT_INLINED __attribute__((noinline))

typedef simd::Vector Vector;

/* Rows of a matrix: right, up, forward, position. */
struct Matrix {
    u128 row[4];
    Matrix();
    Matrix(u128 x, u128 y, u128 z, u128 position);
};

/* A place in the world. */
struct WorldPoint {
    u128 position;

    WorldPoint() {}
};

extern "C" {
/* a * b into out: a point is moved by b first, then by a. Returns out. */
Matrix *Matrix_multiply(Matrix *out, const Matrix *a, const Matrix *b);
f32 fastSin(f32 angle);
f32 fastCos(f32 angle);
f32 fastAtan(f32 tangent);                     /* arc tangent */
}

/* The register of the VU0 that always holds (0, 0, 0, 1); vectors.h declares it. */
#define vf0 vecUnit

typedef int VectorWords __attribute__((vector_size(16)));
typedef long VectorHalves __attribute__((mode(V2DI)));

/* makeVec with a signed result. matching device: the order of the calculations after it depends on the type. */
static inline s128 vectorOf(f32 x, f32 y, f32 z, f32 w)
{
    VectorWords xy, zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}

/* matching device: a value that was handed over by reference keeps the compiler from ending the function with a jump to the last
 * function it calls. In the original these were methods of the vector class. */
static inline f32 valueOf(const f32 &number) { return number; }
static inline void setVector(u128 &to, const u128 &from) { to = from; }

/* matching device: the same for a vector that is handed over by reference, see valueOf. */
static inline f32 xOf(const Vector &v)
{
    f32 x;
    __asm__("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 yOf(const Vector &v) { return xOf((Vector)__builtin_mips5900_prot3w((VectorWords)v)); }

static inline f32 zOf(const Vector &v)
{
    return xOf((Vector)__builtin_mips5900_pcpyud((VectorHalves)v, (VectorHalves)(s128)0));
}

/* The same 128 bits as an integer: the compiler does not convert the result of a call. */
static inline u128 asBits(Vector v) { return (u128)v; }

/* The directions (1, 0, 0) and (0, 1, 0). */
static inline Vector unitX()
{
    Vector v;
    v = __builtin_mips5900_vsub(14, vf0, vf0, v);
    v = __builtin_mips5900_vaddbc(1, vf0, vf0, 8, v);
    return v;
}

static inline Vector unitY()
{
    Vector v;
    v = __builtin_mips5900_vsub(13, vf0, vf0, v);
    v = __builtin_mips5900_vaddbc(2, vf0, vf0, 8, v);
    return v;
}

static inline Vector cross(Vector a, Vector b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* v with a length of 1. */
static inline Vector normalize(Vector v)
{
    Vector r = __builtin_mips5900_vmul(15, v, v, v);
    r = __builtin_mips5900_vaddbc(11, r, r, 2, r);
    r = __builtin_mips5900_vaddbc(15, r, r, 4, r);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vf0, 8, r, 1));
    r = __builtin_mips5900_vmulf(15, v, inverse, r);
    return r;
}

/* A point (w counts as 1) and a direction or a point with its own w, moved by a matrix. */
static inline Vector transformPoint(const Matrix &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, (Vector)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[3], vf0, 8, r);
}

static inline Vector transform(const Matrix &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, (Vector)m.row[0], v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[1], v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[2], v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, (Vector)m.row[3], v, 8, r);
}

/* matching device: a row handed over as a value is taken from the register that was stored, not read back from the matrix. */
static inline Vector rowOf(u128 row) { return (Vector)row; }

/* The same as transform. matching device: each row goes through rowOf. */
static inline Vector transformByRows(const Matrix &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, rowOf(m.row[0]), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[1]), v, 2, r);
    r = __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[2]), v, 4, r);
    return __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[3]), v, 8, r);
}

/* A direction turned by a matrix, without its position. */
static inline Vector rotate(const Matrix &m, Vector v)
{
    Vector r = __builtin_mips5900_vmulbc(15, rowOf(m.row[0]), v, 1, v);
    r = __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[1]), v, 2, r);
    return __builtin_mips5900_vmaddbc(15, r, rowOf(m.row[2]), v, 4, r);
}

/* A point is moved by b first, then by a. */
static inline Matrix operator*(const Matrix &a, const Matrix &b)
{
    Matrix m;
    Matrix_multiply(&m, &a, &b);
    return m;
}

/* A turn around the y axis, as a matrix. */
static inline Matrix rotationY(f32 angle)
{
    Matrix m;
    f32 s = fastSin(angle);
    f32 c = fastCos(angle);
    /* matching device: pack the first row before the three out-of-line calls. */
    s128 x = makeVecHighFirst(c, 0.0f, -s, 0.0f);
    s128 y = simd_Vector_make(0.0f, 1.0f, 0.0f, 0.0f);
    s128 z = simd_Vector_make(s, 0.0f, c, 0.0f);
    s128 w = simd_Vector_make(0.0f, 0.0f, 0.0f, 1.0f);
    m.row[0] = x;
    m.row[1] = y;
    m.row[2] = z;
    m.row[3] = w;
    return Matrix(m);
}

/* A size for each direction, as a matrix. */
static inline Matrix scaling(s128 factors)
{
    Matrix m;
    Vector v = (Vector)factors;
    m.row[0] = (u128)__builtin_mips5900_vsub(14, v, v, v);
    m.row[1] = (u128)__builtin_mips5900_vsub(13, v, v, v);
    m.row[2] = (u128)__builtin_mips5900_vsub(11, v, v, v);
    m.row[3] = (u128)vf0;
    return Matrix(m);
}

/* The smaller of two numbers, in the one instruction that the EE has for it. */
static inline f32 lesser(f32 a, f32 b)
{
    f32 result;
    __asm__("min.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* The larger of two numbers, in the same way. */
static inline f32 greater(f32 a, f32 b)
{
    f32 result;
    __asm__("max.s %0,%1,%2" : "=f"(result) : "f"(a), "f"(b));
    return result;
}

/* The number, but not below -most and not above most. */
static inline f32 limited(f32 value, f32 most) { return lesser(greater(value, -most), most); }

/* A number without its sign. matching device: the instruction itself, the built-in function is placed elsewhere. */
static inline f32 absolute(f32 value)
{
    f32 result;
    __asm__("abs.s %0,%1" : "=f"(result) : "f"(value));
    return result;
}

/* The number without its fraction, calculated in the floating-point unit. */
static inline f32 wholePart(f32 value)
{
    f32 whole;
    __asm__("cvt.w.s %0,%1" : "=f"(whole) : "f"(value));
    __asm__("cvt.s.w %0,%1" : "=f"(whole) : "f"(whole));
    return whole;
}

#define PI 3.1415927f
#define DEGREE 0.017453291f

/* The same angle between -180 and 180 degrees. */
static inline f32 wrapAngle(f32 angle)
{
    f32 wrapped;
    if (angle < 0.0f) {
        f32 turned = angle - PI;
        wrapped = turned - wholePart(turned / (2.0f * PI)) * (2.0f * PI) + PI;
    } else {
        f32 turned = angle + PI;
        wrapped = turned - wholePart(turned / (2.0f * PI)) * (2.0f * PI) - PI;
    }
    return wrapped;
}

#endif
