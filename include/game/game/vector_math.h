#ifndef GAME_GAME_VECTOR_MATH_H
#define GAME_GAME_VECTOR_MATH_H

/*
 * Calculating with vectors of four floats, as small functions around the instructions of the vector unit. A source that includes
 * this needs the option -mvu0-use-vf1-vf31 (all files in src/game/ have it).
 */

#include "game/types.h"
#include "m2c_ee_packed.h"

typedef simd::Floats Vec;

/* matching device: the constant (0, 0, 0, 1) in its register, for the reciprocal of a length. */
register Vec unit asm("vf0");

static inline s128 raw(Vec v) { return (s128)v; }

/* matching device: the parts of a vector as numbers, by moving them into the lowest word. */
static inline f32 getX(Vec v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 getZ(Vec v) { return getX((Vec)m2c_ee_pcpyud((s128)v, 0)); }
static inline f32 getY(Vec v) { return getX((Vec)m2c_ee_prot3w((s128)v)); }

/* In the first part: x * x + y * y + z * z. */
static inline Vec sumOfProducts(Vec a, Vec b)
{
    Vec d = __builtin_mips5900_vmul(15, a, b, a);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    return __builtin_mips5900_vaddbc(15, d, d, 4, d);
}

static inline f32 dot(Vec a, Vec b) { return getX(sumOfProducts(a, b)); }
static inline Vec subtract(Vec a, Vec b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Vec scale(Vec a, f32 factor) { return __builtin_mips5900_vmulf(15, a, factor, a); }

static inline Vec normalize(Vec v)
{
    Vec d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unit, 8, d, 1)), d);
    return d;
}

static inline Vec cross(Vec a, Vec b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline s128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 zw = m2c_ee_ppacw_bits(w, z);
    s128 xy = m2c_ee_ppacw_bits(y, x);
    return m2c_ee_ppacw(zw, xy);
}

static inline s128 setY(s128 v, f32 y)
{
    s128 xy;
    /* matching device: puts the new y above x. */
    asm("pextlw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(v));
    return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), xy);
}

#endif
