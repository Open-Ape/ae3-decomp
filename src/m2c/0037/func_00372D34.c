#include "common.h"
#include "m2c_macros.h"

s32 func_00372B84();                                /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_005CF714(M2C_UNK *, s32);              /* extern */

M2C_UNK *func_00372D34(s32 arg0) {
    M2C_UNK *temp_v0;
    M2C_UNK *var_s0;

    var_s0 = NULL;
    if (func_00372B84(arg0) == 0) {
        temp_v0 = func_0041B800(0x280);
        var_s0 = temp_v0;
        func_005CF714(temp_v0, arg0);
    }
    return var_s0;
}
