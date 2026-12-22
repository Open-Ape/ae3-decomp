#include "common.h"
#include "m2c_macros.h"

s32 func_00101584(M2C_UNK);                         /* extern */
s32 func_0044E280(M2C_UNK);                         /* extern */

s32 func_005B4DB4(s32 arg0, void *arg1) {
    s32 temp_v0;
    s32 var_s0;
    void *temp_t7;

    temp_v0 = func_00101584(0x18);
    var_s0 = temp_v0;
    if (temp_v0 == 0) {
        var_s0 = func_0044E280(0x18);
    }
    temp_t7 = var_s0 + 0x10;
    if (temp_t7 != NULL) {
        func_005B4A30(temp_t7, arg1);
    }
    return var_s0;
}
