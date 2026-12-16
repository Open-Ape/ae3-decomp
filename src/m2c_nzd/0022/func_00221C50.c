/* matching device: -Os -G0 -mno-check-zero-division omits the check for the constant divisor 255. */
#include "common.h"

typedef struct {
    u8 pad[0x306];
    u8 flags[0x103];
} Progress;

extern const Progress D_00649910;

s32 func_00221C50(void)
{
    const u8 *p = (const u8 *)&D_00649910;
    /* matching device: keep the running count in t2 through the four exclusions. */
    register s32 count asm("t2") = 0;
    s32 i;

    for (i = 0; i < 0x103; ++i) {
        if (*((const u8 *)(i + (u32)p) + 0x306))
            ++count;
    }
    if (p[0x408])
        --count;
    if (p[0x3EB])
        --count;
    if (p[0x406])
        --count;
    if (p[0x407])
        --count;
    i = 100;
    i = count * i;
    return i / 255;
}
