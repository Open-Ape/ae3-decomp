#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

static inline f32 GetX(v4sf v)
{
    f32 f;
    __asm__("sll %0,%1,0" : "=r"(f) : "r"(v));
    return f;
}

extern "C" {

void func_00335818(u8 *p, u128 v, f32 scale)
{
    v4sf a = *(v4sf *)(p + 0x190);
    a = __builtin_mips5900_vsub(15, a, (v4sf)v, a);
    a = __builtin_mips5900_vmul(15, a, a, a);
    a = __builtin_mips5900_vaddbc(11, a, a, 2, a);
    a = __builtin_mips5900_vaddbc(15, a, a, 4, a);
    *(f32 *)(p + 0x110) = __builtin_sqrtf(GetX(a)) * scale;
}
}
