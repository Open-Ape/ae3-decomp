#include "common.h"
#include "m2c_macros.h"

void func_003A9960(u32 p)
{
    u32 i;
    u32 count;

    count = M2C_FIELD(p, u16 *, 4);
    i = 0;
    if (count) {
        do {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 0) + (i << 2));
            u32 value = *slot;
            if (value)
                *slot = value - (u32)p;
        } while (++i < count);
    }
    {
        u32 value = M2C_FIELD(p, u32 *, 0);
        if (value)
            M2C_FIELD(p, u32 *, 0) = value - (u32)p;
    }
}
