#include "common.h"

typedef struct {
    u8 pad[0x14];
    s16 h14;
    u8 pad2[2];
} Entry_11680C;

extern u8 *D_006A59F8;

s32 func_0011680C(u8 *self, s32 idx)
{
    s32 i = 0;

    goto top;
more:
    if ((*(Entry_11680C **)(self + 0x64 + idx * 4))[i].h14 != 0)
        return 0;
    ++i;
top:
    if (i < *(s32 *)(D_006A59F8 + 0xC))
        goto more;
    return 1;
}
