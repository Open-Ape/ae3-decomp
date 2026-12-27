#include "common.h"

extern s32 D_00746E00[8];

s32 sdpr2_getConfig(s32 *p)
{
    if (p == 0)
        return -1;
    p[0] = D_00746E00[0];
    p[1] = D_00746E00[1];
    p[2] = D_00746E00[2];
    p[3] = D_00746E00[3];
    p[4] = D_00746E00[4];
    p[5] = D_00746E00[5];
    p[6] = D_00746E00[6];
    p[7] = D_00746E00[7];
    return 0;
}
