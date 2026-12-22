#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_00699BB8;

s32 *func_00385DBC(void *arg0) {
    s32 *var_v0;
    u32 var_t3;

    var_v0 = NULL;
    if (M2C_FIELD(arg0, s32 *, 0) != 0) {
        goto block_5;
    }
    var_t3 = 0;
loop_2:
    var_v0 = (s32 *)((u8 *)&D_00699BB8 + var_t3 * 0x2C);
    var_t3 += 1;
    if (M2C_FIELD(arg0, s32 *, 4) == *var_v0) {
        goto block_5;
    }
    if (var_t3 < 6U) {
        goto loop_2;
    }
    var_v0 = NULL;
block_5:
    return var_v0;
}
