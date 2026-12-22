#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00720CA0;

s32 func_003B3C10(u32 arg0) {
    s32 var_v0;

    var_v0 = -1;
    if (arg0 >= 0x24U) {
        goto block_2;
    }
    var_v0 = ((s32 *)&D_00720CA0)[arg0];
block_2:
    return var_v0;
}
