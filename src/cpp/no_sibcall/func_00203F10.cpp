#include "common.h"

typedef int v4si __attribute__((vector_size(16)));

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    v4si zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return (u128)__builtin_mips5900_ppacw((v4si)zw, xy);
}

extern "C" s32 func_00207F84(void);
extern "C" s32 func_0034A6BC(void);
extern "C" void *PlayerEntity_create(s32 id, u128 a, u128 b);
extern "C" void MGSPlayerEntity_create(s32 id, u128 a, u128 b);

extern "C" void func_00203F10(void)
{
    if (func_00207F84() == 0) {
        u128 b = MakeVec4(0, 0, 1, 0);
        PlayerEntity_create(func_0034A6BC(), MakeVec4(0, 0, 0, 0), b);
    } else {
        u128 a = MakeVec4(0, 0, 0, 0);
        u128 b = MakeVec4(0, 0, 1, 0);
        MGSPlayerEntity_create(func_0034A6BC(), a, b);
    }
}
