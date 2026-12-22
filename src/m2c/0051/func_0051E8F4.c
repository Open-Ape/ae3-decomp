#include "common.h"
#include "m2c_macros.h"

s32 func_0051E8F4(void *arg0, s32 arg1, s32 arg2) {
    s32 var_t6;
    void *var_a0;

    var_a0 = arg0;
    var_t6 = 0;
loop_1:
    if (M2C_FIELD(var_a0, s32 *, 0x1D8) == 0) {
        goto block_3;
    }
    var_t6 += 1;
    goto block_5;
block_3:
    M2C_FIELD(var_a0, s32 *, 0x1D8) = arg1;
    M2C_FIELD(var_a0, s32 *, 0x1DC) = arg2;
    return (var_t6 | 0x4000) & 0xFFFF;
block_5:
    var_a0 += 8;
    if (var_t6 < 8) {
        goto loop_1;
    }
    return 0;
}
