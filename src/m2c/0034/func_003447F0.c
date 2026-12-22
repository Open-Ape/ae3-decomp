#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00332CAC(M2C_UNK **, s32, s32);        /* extern */
M2C_UNK **func_0041B800(M2C_UNK);                   /* extern */

M2C_UNK **func_003447F0(s32 *arg0, s32 arg1) {
    M2C_UNK **temp_v0_2;
    M2C_UNK **var_v0;
    s32 temp_v0;

    temp_v0 = func_003447B0(arg1);
    var_v0 = NULL;
    if (temp_v0 != -1) {
        temp_v0_2 = func_0041B800(0xF0);
        func_00332CAC(temp_v0_2, *arg0, temp_v0);
        var_v0 = temp_v0_2;
    }
    return var_v0;
}
