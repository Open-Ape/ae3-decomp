#include "common.h"
#include "m2c_macros.h"

s32 _Znwj(M2C_UNK);                                 /* extern */
s32 func_00112CC4();                                /* extern */
M2C_UNK func_0046CA74(s32, s32);                    /* extern */

s32 func_00112CE8(s32 arg0) {
    s32 temp_v0;
    s32 var_v0;

    if (func_00112CC4() != 3) {
        temp_v0 = _Znwj(0x60);
        func_0046CA74(temp_v0, arg0);
        var_v0 = temp_v0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
