#include "common.h"

extern u8 D_00649910[];

s32 func_00292FBC(s32 start, s32 count)
{
    s32 total = 0;
    if (count > 0) {
        u8 *p = (u8 *)((s32)D_00649910 + start) + 0x306;
        do {
            if (*p)
                total++;
            ++p;
        } while (--count);
    }
    return total;
}
