/* matching device: -O2 -G0 -fno-cprop-registers for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_003A6E88(u32 p)
{
    /* matching device: keep separate indices for the two pointer relocation loops. */
    register u32 i asm("t2");
    u32 j;
    u32 count;

    if (M2C_FIELD(p, u32 *, 16))
        M2C_FIELD(p, u32 *, 16) -= p;
    if (M2C_FIELD(p, u32 *, 20))
        M2C_FIELD(p, u32 *, 20) -= p;

    count = M2C_FIELD(p, u16 *, 44);
    i = 0;
    if (count) {
        do {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 24) + (i << 2));
            u32 value = *slot;
            if (value)
                *slot = value - p;
        } while (++i < count);
    }
    if (M2C_FIELD(p, u32 *, 24))
        M2C_FIELD(p, u32 *, 24) -= p;

    count = M2C_FIELD(p, u16 *, 46);
    j = 0;
    if (count) {
        do {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 32) + (j << 2));
            u32 value = *slot;
            if (value)
                *slot = value - p;
        } while (++j < count);
    }
    if (M2C_FIELD(p, u32 *, 28))
        M2C_FIELD(p, u32 *, 28) -= p;
    if (M2C_FIELD(p, u32 *, 32))
        M2C_FIELD(p, u32 *, 32) -= p;
}
