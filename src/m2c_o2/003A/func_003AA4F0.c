#include "common.h"
#include "m2c_macros.h"

void func_003AA4F0(u32 p)
{
    u32 i;
    u32 count;

    count = M2C_FIELD(p, u32 *, 8);
    for (i = 0; i < count; i++) {
        {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 4) + (i << 2));
            if (*slot)
                *slot -= (u32)p;
        }
        {
            u32 *slot = (u32 *)(M2C_FIELD(p, u32 *, 0) + (i << 2));
            if (*slot)
                *slot -= (u32)p;
        }
    }
    if (M2C_FIELD(p, u32 *, 0))
        M2C_FIELD(p, u32 *, 0) -= (u32)p;
    if (M2C_FIELD(p, u32 *, 4))
        M2C_FIELD(p, u32 *, 4) -= (u32)p;
}
