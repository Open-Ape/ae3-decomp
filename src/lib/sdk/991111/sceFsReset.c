#include "common.h"

extern s32 D_006A181C;
extern u8 D_0076D6E8[];
void *memset(void *, s32, u32);

s32 sceFsReset(void)
{
    D_006A181C = 0;
    memset(D_0076D6E8, 0, 4);
    return 0;
}
