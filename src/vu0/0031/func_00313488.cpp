#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {

u128 func_00313488(u128 v)
{
    v4sf a;
    a = __builtin_mips5900_vsub(13, vz, vz, a);
    a = __builtin_mips5900_vaddbc(2, vz, vz, 8, a);
    a = __builtin_mips5900_vmulf(15, a, 7.0f, a);
    return (u128)__builtin_mips5900_vadd(15, (v4sf)v, a, (v4sf)v);
}
}
