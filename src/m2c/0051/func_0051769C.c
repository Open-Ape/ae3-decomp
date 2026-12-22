#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_00101584();                        /* extern */
M2C_UNK *func_0044E280();                        /* extern */
M2C_UNK func_00517120(); /* extern */

M2C_UNK *func_0051769C(s32 arg0, s32 arg1, void *arg2, s32 arg3) {
    M2C_UNK *var_s0;
    M2C_UNK *var_v0;
    s32 temp_s0;

    if (arg1 != 0) {
        temp_s0 = arg1 * 0x30;
        var_v0 = func_00101584(temp_s0);
        if (var_v0 == NULL) {
            var_v0 = func_0044E280(temp_s0);
        }
        var_s0 = var_v0;
    } else {
        var_s0 = NULL;
    }
    func_00517120(arg2, arg3, var_s0, 0);
    return var_s0;
}
