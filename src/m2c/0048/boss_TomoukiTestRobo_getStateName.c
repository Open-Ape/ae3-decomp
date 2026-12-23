#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A52A8;

s32 boss_TomoukiTestRobo_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 9) {
        goto block_2;
    }
    return ((s32 *)&D_006A52A8)[arg1];
block_2:
    return 0;
}
