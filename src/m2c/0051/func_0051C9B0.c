#include "common.h"
#include "m2c_macros.h"

typedef int v4si __attribute__((vector_size(16)));
static inline v4si zero_vector(void)
{
    v4si pair;
    /* matching device: splat a scalar zero using the vector pack helper */
    __asm__("ppacw %0,%1,%1" : "=r"(pair) : "r"(0.0f));
    return __builtin_mips5900_ppacw(pair, pair);
}

void func_0051C9B0(void *p)
{
    v4si zero = zero_vector();
    M2C_FIELD(p, s32 *, 0) = -1;
    M2C_FIELD(p, v4si *, 0x10) = zero;
    M2C_FIELD(p, v4si *, 0x20) = zero;
    M2C_FIELD(p, s32 *, 0xB0) = 0;
    M2C_FIELD(p, s32 *, 0xB4) = 4;
    M2C_FIELD(p, s32 *, 0x140) = 0;
    M2C_FIELD(p, s32 *, 0x144) = 4;
    M2C_FIELD(p, s32 *, 0x210) = 0;
    M2C_FIELD(p, s32 *, 0x214) = 4;
    M2C_FIELD(p, s32 *, 0x320) = 0;
    M2C_FIELD(p, s32 *, 0x324) = 4;
}
