#ifndef GAME_SYSTEM_CURVE_MATH_H
#define GAME_SYSTEM_CURVE_MATH_H

#include "game/types.h"

/*
 * Calculating with vectors for the sources of the curves (src/game/system/curve.cpp and the folder beside it).
 */
using simd::Floats;

typedef int Words __attribute__((vector_size(16)));

/* matching device: an object with a destructor keeps the last call of a function a call. */
struct Frame {
    ~Frame() {}
};

static inline u128 bits(Floats v) { return (u128)v; }
static inline Floats subtract(Floats a, Floats b) { return __builtin_mips5900_vsub(15, a, b, a); }
static inline Floats add(Floats a, Floats b) { return __builtin_mips5900_vadd(15, a, b, a); }
static inline Floats scale(Floats a, f32 factor) { return __builtin_mips5900_vmulf(15, a, factor, a); }

static inline f32 lengthSquared(Floats v)
{
    v = __builtin_mips5900_vmul(15, v, v, v);
    v = __builtin_mips5900_vaddbc(11, v, v, 2, v);
    v = __builtin_mips5900_vaddbc(15, v, v, 4, v);
    f32 x;
    /* matching device: read the lowest number without converting it. */
    asm("sll %0,%1,0" : "=r"(x) : "r"(v));
    return x;
}

/* matching device: pack two numbers without a way through the memory. */
static inline Words pack(f32 low, f32 high)
{
    Words pair;
    asm("ppacw %0,%1,%2" : "=r"(pair) : "r"(high), "r"(low));
    return pair;
}

static inline Floats makeVector(f32 x, f32 y, f32 z, f32 w)
{
    Words zw = pack(z, w);
    Words xy = pack(x, y);
    return (Floats)__builtin_mips5900_ppacw(zw, xy);
}

static inline f32 distanceSquared(const u128 &from, const u128 &to)
{
    return lengthSquared(subtract((Floats)to, (Floats)from));
}

#endif
