/* Length of a polyline: sum of the distances between consecutive points (func_0021B178 = count,
   func_0021B180 = point i). */
#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern "C" {
s32 func_0021B178(void *);
s128 func_0021B180(void *, s32);
}

/* matching device: low word of a 128-bit value as float (qmfc2 by the compiler, sll x,x,0) */
static inline f32 GetX_21B194(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

static inline f32 Distance(v4sf a, v4sf b)
{
    v4sf d;
    d = __builtin_mips5900_vsub(15, a, b, d);
    d = __builtin_mips5900_vmul(15, d, d, d);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    return __builtin_sqrtf(GetX_21B194(d));
}

extern "C" f32 func_0021B194(void *self)
{
    s32 i;
    f32 len;
    /* matching device: stage the initial length through f0. */
    register f32 zero asm("$f0") = 0.0f;

    len = zero;
    for (i = 0; i < func_0021B178(self) - 1; i++)
        len += Distance((v4sf)func_0021B180(self, i), (v4sf)func_0021B180(self, i + 1));
    return len;
}
