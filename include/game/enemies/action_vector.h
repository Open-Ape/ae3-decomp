#ifndef GAME_ENEMIES_ACTION_VECTOR_H
#define GAME_ENEMIES_ACTION_VECTOR_H

/*
 * Calculations with vectors for the actions and the parts of an enemy. Vectors of the vector unit are Floats, vectors in the
 * general registers are s128; both hold x, y, z, w. Needs -mvu0-use-vf1-vf31.
 */

#include "game/types.h"
#include "m2c_ee_packed.h"

using simd::Floats;

/* matching device: the constant register of the vector unit, (0, 0, 0, 1) */
register Floats unitW asm("vf0");

/* A vector in memory as one of the vector unit. */
static inline const Floats &floats(const simd::Vector &v) { return (const Floats &)v.quad; }

static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats scale(Floats v, f32 factor) { return __builtin_mips5900_vmulf(15, v, factor, v); }

/* The same for vectors in the general registers. */
static inline u128 addQuads(u128 a, u128 b) { return (u128)__builtin_mips5900_vadd(15, (Floats)a, (Floats)b, (Floats)a); }
static inline u128 subtractQuads(u128 a, u128 b) { return (u128)__builtin_mips5900_vsub(15, (Floats)a, (Floats)b, (Floats)a); }
static inline u128 scaleQuad(u128 v, f32 factor) { return (u128)__builtin_mips5900_vmulf(15, (Floats)v, factor, (Floats)v); }

static inline Floats negate(Floats v)
{
    Floats zero;
    zero = __builtin_mips5900_vsub(15, unitW, unitW, zero);
    return __builtin_mips5900_vsub(15, zero, v, zero);
}

/* (0, 1, 0, 1) */
static inline Floats upVector()
{
    Floats v;
    v = __builtin_mips5900_vsub(13, unitW, unitW, v);
    return __builtin_mips5900_vaddbc(2, unitW, unitW, 8, v);
}

/* The same for the general registers. */
static inline u128 upQuad()
{
    Floats v;
    v = __builtin_mips5900_vsub(13, unitW, unitW, v);
    return (u128)__builtin_mips5900_vaddbc(2, unitW, unitW, 8, v);
}

/* x + y + z in the first lane */
static inline Floats sumLanes(Floats v)
{
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    return __builtin_mips5900_vaddbc(15, v, v, 4, v);
}

static inline Floats dotLanes(Floats a, Floats b) { return sumLanes(__builtin_mips5900_vmul(15, a, b, a)); }

/* The first lane as a number. matching device: sign-extend the low word before it goes to the float register. */
template <class Quad>
static inline f32 firstLane(Quad v)
{
    f32 x;
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

static inline f32 lengthSquared(Floats v) { return firstLane(dotLanes(v, v)); }

/* The vector with the length 1. */
static inline Floats normalize(Floats v)
{
    Floats d = dotLanes(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unitW, 8, d, 1));
    return __builtin_mips5900_vmulf(15, v, inverse, v);
}

/* matching device: the same with the result in another register than v. */
static inline Floats normalizeCopy(Floats v)
{
    Floats d;
    d = __builtin_mips5900_vmul(15, v, v, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    d = __builtin_mips5900_vmulf(15, v, __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unitW, 8, d, 1)), d);
    return d;
}

/* And the same for the general registers. */
static inline u128 normalizeQuad(Floats v)
{
    Floats d = dotLanes(v, v);
    f32 inverse = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(unitW, 8, d, 1));
    return (u128)__builtin_mips5900_vmulf(15, v, inverse, d);
}

/* The vector at right angles on both. */
static inline Floats cross(Floats a, Floats b)
{
    return __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
}

static inline f32 getX(s128 v) { return firstLane(v); }
template <class Quad>
static inline f32 getY(Quad v) { return firstLane(__builtin_mips5900_prot3w((m2c_ee_v4si)v)); }
static inline f32 getZ(s128 v) { return firstLane(m2c_ee_pcpyud(v, (s128)0)); }
static inline f32 getW(s128 v) { return firstLane(m2c_ee_prot3w(m2c_ee_pcpyud(v, (s128)0))); }

/* A number between the first two lanes of a vector. matching device: the number goes straight to the general register. */
template <class Quad>
static inline s128 interleave(f32 number, Quad v)
{
    s128 low;
    asm("pextlw %0,%1,%2" : "=r"(low) : "r"(number), "r"(v));
    return low;
}

/* The vector with another x, y, z or w. */
static inline s128 withX(s128 v, f32 x) { return m2c_ee_pcpyld(m2c_ee_pcpyud(v, v), m2c_ee_prot3w(interleave(x, v))); }
static inline s128 withZ(s128 v, f32 z) { return m2c_ee_pcpyld(m2c_ee_prot3w(interleave(z, m2c_ee_pcpyud(v, v))), v); }
static inline s128 withW(s128 v, f32 w) { return m2c_ee_pcpyld(m2c_ee_prot3w(m2c_ee_ppacw_bits(w, v)), v); }

/* matching device: a template, so that it also takes the register of the vector unit. */
template <class Quad>
static inline s128 withY(Quad v, f32 y)
{
    m2c_ee_v2di pair = (m2c_ee_v2di)v;
    m2c_ee_v2di high = __builtin_mips5900_pcpyud(pair, pair);
    return (s128)__builtin_mips5900_pcpyld(high, (m2c_ee_v2di)interleave(y, v));
}

/* The vector x, y, z, w. matching device: the low words of the floats are packed in the general registers. */
static inline s128 makeVector(f32 x, f32 y, f32 z, f32 w)
{
    s128 xy = m2c_ee_ppacw_bits(y, x);
    s128 zw = m2c_ee_ppacw_bits(w, z);
    return m2c_ee_ppacw(zw, xy);
}

/* The same with the halves made in the other order. */
static inline s128 makeColor(f32 red, f32 green, f32 blue, f32 alpha)
{
    s128 zw = m2c_ee_ppacw_bits(alpha, blue);
    s128 xy = m2c_ee_ppacw_bits(green, red);
    return m2c_ee_ppacw(zw, xy);
}

#endif
