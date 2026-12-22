#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(M2C_UNK);                         /* extern */
s32 func_0044E280(M2C_UNK);                         /* extern */
M2C_UNK func_005B7DAC(s32, s32);                    /* extern */

s32 func_005B804C(s32 arg0, s32 arg1) {
    s32 temp_t7;
    s32 temp_v0;
    s32 var_s0;

    temp_v0 = func_00101584(0x18);
    var_s0 = temp_v0;
    if (temp_v0 == 0) {
        var_s0 = func_0044E280(0x18);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != 0) {
        func_005B7DAC(temp_t7, arg1);
    }
    return var_s0;
}
