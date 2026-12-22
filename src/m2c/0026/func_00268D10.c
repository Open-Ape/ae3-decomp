#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00269838(s32, s32);                    /* extern */
s32 func_0026B74C();                                /* extern */

s32 func_00268D10(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_v0;

    var_s0 = arg2 & 0xFF;
    temp_v0 = func_0026B74C(arg0, arg1);
    if (temp_v0 != 0) {
        func_00269838(temp_v0, var_s0);
        var_v0 = 1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
