#include "common.h"

extern u8 D_00649910[];

s32 func_002369B4(void)
{
    u8 *base = D_00649910;
    s32 i = 1;
    u8 *e;
loop:
    e = base + i * 4;
    i++;
    if (*(s32 *)(e + 0x1C) == 2)
        return 1;
    if (i < 8)
        goto loop;
    return 0;
}
