#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006A3248;

s32 func_0044A044(s32 arg0, s32 arg1) {
    if (arg1 >= 7) {
        goto block_2;
    }
    return ((s32 *)&D_006A3248)[arg1];
block_2:
    return 0;
}
