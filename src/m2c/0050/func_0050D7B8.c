#include "common.h"

extern u8 func_0025C450(s32);

s32 func_0050D7B8(void *self, s32 filter, s32 skip)
{
    s32 index = ((s32 *)self)[10];
    filter &= 0xFF;
    skip &= 0xFF;
    if (index == 0)
        return 1;
    if (index == 1)
        return filter;
    if (skip)
        return 0;
    return func_0025C450(index - 2);
}
