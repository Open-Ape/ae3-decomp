#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {
u128 *func_00221644();

u128 func_0037A948(void)
{
    u128 *p = func_00221644();
    return p ? p[3] : (u128)vz;
}
}
