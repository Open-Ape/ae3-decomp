#ifndef GAME_BOSSES_BOSS_VECTOR_H
#define GAME_BOSSES_BOSS_VECTOR_H

/* Vectors as 128-bit values in the general registers. */

#ifndef SIMD_VECTOR_AS_FLOATS
#define SIMD_VECTOR_AS_FLOATS       /* simd::Vector is the vector type of the compiler here, see game/types.h */
#endif
#include "common.h"

/* The vector x, y, z, w. matching device: the low words of the floats are packed in general registers, as in the game. */
static inline __attribute__((always_inline)) u128 vector(f32 x, f32 y, f32 z, f32 w)
{
    typedef int Words __attribute__((vector_size(16)));
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

/* The vector x, y, z, 0. matching device: as above, the other half first. */
static inline __attribute__((always_inline)) u128 vector3(f32 x, f32 y, f32 z)
{
    typedef int Words __attribute__((vector_size(16)));
    Words xy, zw;
    asm("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    asm("ppacw %0,%1,%2" : "=r"(zw) : "r"(0.0f), "r"(z));
    return (u128)__builtin_mips5900_ppacw(zw, xy);
}

#endif
