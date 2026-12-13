#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

extern "C" {

void func_003A07A8(v4sf *p, u128 v, f32 x)
{
    v4sf a = (v4sf)v;
    a = __builtin_mips5900_vmulf(15, a, x, a);
    p[15] = __builtin_mips5900_vadd(15, p[15], a, p[15]);
}
}
