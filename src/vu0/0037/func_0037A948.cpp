#include "common.h"

typedef float v4sf __attribute__((vector_size(16)));

register v4sf vz asm("vf0");
extern "C" {
u128 *getPlayer();

u128 func_0037A948(void)
{
    u128 *p = getPlayer();
    return p ? p[3] : (u128)vz;
}
}
