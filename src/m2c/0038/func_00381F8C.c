#include "common.h"
#include "m2c_macros.h"

s32 func_00381DDC();                                /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_005FA378(M2C_UNK *, s32, s32);         /* extern */

M2C_UNK *func_00381F8C(s32 arg0, s32 arg1) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;

    var_s0 = NULL;
    if (func_00381DDC(arg0) == 0) {
        temp_v0 = func_0041B800(0x8D0);
        var_s0 = temp_v0;
        func_005FA378(temp_v0, arg0, arg1);
    }
    return var_s0;
}
