#include "common.h"

void func_002B15DC(u8 *p)
{
    s32 i = 0;
    do {
        /* matching device: keep the subobject and element cursors distinct. */
        s32 offset = i * 4;
        s32 *sub = (s32 *)(offset + (u32)(p + 12));
        __asm__("" : "+r"(offset) : "r"(sub));
        _Bool *flag = (_Bool *)(i + (u32)p + 100);
        u8 *item = p + offset;
        *flag = 0;
        *(s32 *)(item + 68) = 0;
        sub[24] = 0;
        sub[32] = 0;
        i++;
    } while (i < 8);
}
