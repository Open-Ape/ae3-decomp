/* matching device: -O2 -G0 -fno-cprop-registers for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_003A9790(u32 p)
{
    /* matching device: index register for the pointer relocation loop. */
    register u32 i asm("t2");
    u32 count;

    if (M2C_FIELD(p, u32 *, 0))
        M2C_FIELD(p, u32 *, 0) -= p;
    if (M2C_FIELD(p, u32 *, 4))
        M2C_FIELD(p, u32 *, 4) -= p;
    count = M2C_FIELD(p, u16 *, 16);
    i = 0;
    if (count) {
        do {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 8) + (i << 2));
            u32 value = *slot;
            if (value)
                *slot = value - (u32)p;
        } while (++i < count);
    }
    {
        u32 value = M2C_FIELD(p, u32 *, 8);
        if (value)
            M2C_FIELD(p, u32 *, 8) = value - (u32)p;
    }
}
