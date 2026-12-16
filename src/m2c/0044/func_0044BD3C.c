#include "common.h"
typedef int v4si_44BD3C __attribute__((vector_size(16)));
s128 func_0044BD3C(f32 x, f32 y, f32 z, f32 w)
{
    v4si_44BD3C xy, zw;
    union { f32 f; s32 i; } a, b, c, d;
    a.f = x; b.f = y; c.f = z; d.f = w;
    __asm__("ppacw %0,%1,%2" : "=r"(xy) : "r"(b.i), "r"(a.i));
    __asm__("ppacw %0,%1,%2" : "=r"(zw) : "r"(d.i), "r"(c.i));
    return (s128)__builtin_mips5900_ppacw(zw, xy);
}
