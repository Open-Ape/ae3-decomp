#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_003AF600();            /* extern */
M2C_UNK func_003AF680();            /* extern */
s128 *func_003B3CE0();                      /* extern */

s128 *func_003AF8F0(s32 arg0, s128 *arg1) {
    s128 *temp_v0;
    s128 *var_s1;
    s128 *var_s2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_a2_5;
    s32 var_s0;

    var_s1 = arg1;
    var_s0 = arg0;
    temp_v0 = func_003B3CE0(arg0, 4);
    var_s2 = temp_v0;
    func_003AF8B8(temp_v0);
    M2C_FIELD(var_s2, s32 *, 0x38) = var_s0;
    func_003AF8A8(var_s2, var_s1);
    temp_a2 = M2C_FIELD(var_s1, s32 *, 0x14);
    if (temp_a2 == 0) {
        goto block_2;
    }
    func_003AF478(var_s2, M2C_FIELD(var_s1, u32 *, 0x10), temp_a2);
block_2:
    temp_a2_2 = M2C_FIELD(var_s1, s32 *, 0x1C);
    if (temp_a2_2 == 0) {
        goto block_4;
    }
    func_003AF680(var_s2, M2C_FIELD(var_s1, s32 *, 0x18), temp_a2_2);
block_4:
    temp_a2_3 = M2C_FIELD(var_s1, s32 *, 0x24);
    if (temp_a2_3 == 0) {
        goto block_6;
    }
    func_003AF6F8(var_s2, M2C_FIELD(var_s1, u32 *, 0x20), temp_a2_3);
block_6:
    temp_a2_4 = M2C_FIELD(var_s1, s32 *, 0x2C);
    if (temp_a2_4 == 0) {
        goto block_8;
    }
    func_003AF530(var_s2, M2C_FIELD(var_s1, u32 *, 0x28), temp_a2_4);
block_8:
    temp_a2_5 = M2C_FIELD(var_s1, s32 *, 0x34);
    if (temp_a2_5 == 0) {
        goto block_10;
    }
    func_003AF600(var_s2, M2C_FIELD(var_s1, s32 *, 0x30), temp_a2_5);
block_10:
    return var_s2;
}
