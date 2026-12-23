#include "common.h"

extern s32 D_006A4800[];

s32 boss_GimmickManager_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 5) {
        goto block_2;
    }
    return D_006A4800[arg1];
block_2:
    return 0;
}
