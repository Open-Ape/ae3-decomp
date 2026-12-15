#include "common.h"

s32 func_0026FCB8(u8 *p)
{
    s32 i;
    u8 *e;

    i = 1;
loop:
    e = p + i * 4;
    i++;
    if (*(s32 *)(e + 0x1C) == 2) {
        return 1;
    }
    if (i < 8) {
        goto loop;
    }
    return 0;
}
