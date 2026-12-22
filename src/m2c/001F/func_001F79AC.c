#include "common.h"
#include "m2c_macros.h"

extern s32 D_00646A08[];

s32 func_001F79AC(void *arg0) {
    s32 temp_t7;
    s32 var_v0;
    void *var_s0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    var_s0 = arg0;
    if ((u32) (temp_t7 - 1) >= 0xCU) {
        goto block_6;
    }
    var_v0 = 1;
    if (D_00646A08[temp_t7 - 1] >= M2C_FIELD(arg0, s32 *, 8)) {
        goto block_6;
    }
    if (func_001F796C(arg0) == 0) {
        goto block_5;
    }
    var_v0 = 0;
    if (M2C_FIELD(var_s0, s32 *, 4) != 2) {
        goto block_6;
    }
    var_v0 = 1;
    if (M2C_FIELD(var_s0, s32 *, 8) == 0x1D) {
        goto block_6;
    }
block_5:
    var_v0 = 0;
block_6:
    return var_v0;
}
