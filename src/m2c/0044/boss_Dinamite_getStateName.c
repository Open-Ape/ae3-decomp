#include "common.h"

extern s32 D_006A3300[];

s32 boss_Dinamite_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 5) {
        goto block_2;
    }
    return D_006A3300[arg1];
block_2:
    return 0;
}
