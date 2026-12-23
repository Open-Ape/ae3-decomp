#include "common.h"

extern s32 D_006A4620[];

s32 boss_Pink_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 0x12) {
        goto block_2;
    }
    return D_006A4620[arg1];
block_2:
    return 0;
}
