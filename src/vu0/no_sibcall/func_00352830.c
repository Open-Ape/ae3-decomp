#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));
register v4sf vz asm("vf0");

void func_00349430(u128, u128, f32);

void func_00352830(void *unused, u128 a, u128 b)
{
    v4sf z, n;
    z = __builtin_mips5900_vsub(15, vz, vz, z);
    n = __builtin_mips5900_vsub(15, z, (v4sf)b, n);
    func_00349430(a, (u128)n, 1.0f);
}
