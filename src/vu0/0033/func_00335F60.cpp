#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
typedef int v4si __attribute__((vector_size(16)));

static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" {

int func_00335F60(v4sf *p, u128 v)
{
    v4sf a = (v4sf)v, b = p[14];
    v4sf x = __builtin_mips5900_vopmsub(__builtin_mips5900_vopmula(a, b), b, a);
    return GetX((v4sf)__builtin_mips5900_prot3w((v4si)x)) < 0.0f ? 1 : 2;
}
}
