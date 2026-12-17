#include "common.h"

s32 func_004D37DC(u8 **self)
{
    s32 count = 0;
    s32 i;
    for (i = 0; i < 64; ++i) {
        u8 *item = self[0x74 / 4] + i * 0x180;
        if (item[0x20] && item[0x12B])
            ++count;
    }
    return count;
}
