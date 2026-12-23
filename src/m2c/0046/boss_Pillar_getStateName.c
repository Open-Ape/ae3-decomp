#include "common.h"

extern s32 D_006A47D0[];

s32 boss_Pillar_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 3) {
        goto block_2;
    }
    return D_006A47D0[arg1];
block_2:
    return 0;
}
