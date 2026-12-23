#include "common.h"

extern s32 D_0069E5D0[];

s32 sceDmaGetChan(u32 i)
{
    if (i < 10) {
        return D_0069E5D0[i];
    }
    return 0;
}
