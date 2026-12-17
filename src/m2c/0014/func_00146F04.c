#include "common.h"

extern u8 D_00730CD0[];

s32 func_00146F04(s32 i)
{
    for (++i; i < 22; ++i) {
        if (D_00730CD0[i])
            return i;
    }
    return -1;
}
