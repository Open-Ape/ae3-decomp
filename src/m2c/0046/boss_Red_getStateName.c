#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A4B80;

s32 boss_Red_getStateName(s32 arg0, s32 arg1) {
    if (arg1 >= 0x15) {
        goto block_2;
    }
    return ((s32 *)&D_006A4B80)[arg1];
block_2:
    return 0;
}
