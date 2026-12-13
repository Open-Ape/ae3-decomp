#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {

u128 func_0044BE04(u128 a)
{
    v4sf v = (v4sf)a;
    v4sf d = __builtin_mips5900_vmul(15, v, v, v);
    d = __builtin_mips5900_vaddbc(11, d, d, 2, d);
    d = __builtin_mips5900_vaddbc(15, d, d, 4, d);
    f32 inv = __builtin_mips5900_vwaitq(__builtin_mips5900_vrsqrt(vz, 8, d, 1));
    v = __builtin_mips5900_vmulf(15, v, inv, v);
    return (u128)v;
}
}
