#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline u128 Q(v4sf a)
{
    return (u128)a;
}
static inline u128 Q(v4si a)
{
    return (u128)a;
}
static inline v4sf F(u128 a)
{
    return (v4sf)a;
}

static inline u128 MakeVec4(f32 x, f32 y, f32 z, f32 w)
{
    v4si xy;
    u128 zw;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(y), "r"(x));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(w), "r"(z));
    return Q(__builtin_mips5900_ppacw((v4si)zw, xy));
}

extern "C" {

u128 func_0053239C(void)
{
    v4sf a = F(MakeVec4(0, 4, 0, 1));
    v4sf b = F(MakeVec4(0, 0, 20, 1));
    return Q(__builtin_mips5900_vadd(15, a, b, a));
}
}
