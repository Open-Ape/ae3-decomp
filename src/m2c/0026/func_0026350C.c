#include "common.h"

s32 func_00263384();                                /* extern */
s32 func_00263480(s32, s32, s32);                   /* extern */

s32 func_0026350C(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_00263384(arg0, arg1);
    if (temp_v0 >= 0) {
        var_v0 = func_00263480(arg0, temp_v0, arg2);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
