#ifndef GAME_ENEMIES_NAVIGATION_MATH_H
#define GAME_ENEMIES_NAVIGATION_MATH_H

/*
 * Vectors for the files navigation_*.cpp. A point or a direction is x, y, z and w in one register of 128 bits; y points up.
 * The vector unit (Floats) calculates, single numbers are taken out and put in with the packing instructions of the
 * processor. Needs -mvu0-use-vf1-vf31.
 */

#include "game/types.h"
#include "m2c_ee_packed.h"
#include "name_compare.h"

using simd::Floats;
using simd::Vector;

/* matching device: the constant register of the vector unit, (0, 0, 0, 1). */
register Floats vuUnitW asm("vf0");

/* Three axes and a position. */
struct NavMatrix {
    Vector axis[3];
    Vector position;
};

/* ---- single numbers of a vector ---- */

static inline f32 getX(u128 v)
{
    f32 x;
    /* matching device: the low word of the register is the float. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getX(Floats v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getY(u128 v) { return getX(m2c_ee_prot3w(v)); }
static inline f32 getZ(u128 v) { return getX(m2c_ee_pcpyud(v, 0)); }
static inline f32 getW(u128 v) { return getX(m2c_ee_prot3w(m2c_ee_pcpyud(v, 0))); }

/* The first number of v, then the given one. */
static inline u128 interleave(f32 number, u128 v)
{
    u128 low;
    /* matching device: the float goes into the packed word without a conversion. */
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(number), "r"(v));
    return low;
}

static inline u128 withX(u128 v, f32 x) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(interleave(x, v))); }
static inline u128 withY(u128 v, f32 y) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), interleave(y, v)); }
static inline u128 withZ(u128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(interleave(z, m2c_ee_pcpyud(v, v))), v); }
static inline u128 withW(u128 v, f32 w) { return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v); }

/* The same for what the vector unit has calculated, and for a stored vector. The compiler takes no cast of a result inside
 * of an argument, so it stands here. */
static inline u128 withW(Floats v, f32 w)
{
    u128 bits = (u128)v;
    return withW(bits, w);
}
#ifndef SIMD_VECTOR_AS_FLOATS
static inline u128 withW(const Vector &v, f32 w) { return withW(v.quad, w); }
#endif

/* matching device: always inline, so that equal numbers share a register. */
static inline __attribute__((always_inline)) u128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    u128 zw = m2c_ee_ppacw_bits(w, z);
    u128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

/* 1 if two vectors are not the same bit by bit, otherwise 0. */
static inline s64 isDifferent(u128 a, u128 b)
{
    s64 different;
    /* matching device: the answer is made before the branch that uses it. */
    asm("sltu %0,$0,%1" : "=r"(different) : "r"(nameDifference(a, b)));
    return different;
}

/* ---- whole vectors ---- */

static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats scale(Floats v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

/* x + y + z, in the x of the result. */
static inline Floats sumXYZ(Floats v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline f32 dot(Floats a, Floats b) { return getX(sumXYZ(__builtin_mips5900_vmul(15, a, b, a))); }
static inline f32 length(Floats v) { return __builtin_sqrtf(dot(v, v)); }

static inline Floats normalized(Floats v)
{
    Floats sum = __builtin_mips5900_vmul(15, v, v, v);
    sum = __builtin_mips5900_vaddbc(11, sum, sum, 2, sum);
    sum = __builtin_mips5900_vaddbc(15, sum, sum, 4, sum);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vuUnitW, 8, sum, 1));
    sum = __builtin_mips5900_vmulf(15, v, inverse, sum);
    return sum;
}

static inline Floats cross(Floats a, Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

/* The direction v, turned and scaled by the axes of a matrix. */
static inline Floats rotate(const NavMatrix &m, Floats v)
{
    Floats sum = __builtin_mips5900_vmulbc(15, m.axis[0], v, 1, v);
    sum = __builtin_mips5900_vmaddbc(15, sum, m.axis[1], v, 2, v);
    return __builtin_mips5900_vmaddbc(15, sum, m.axis[2], v, 4, v);
}

#endif
