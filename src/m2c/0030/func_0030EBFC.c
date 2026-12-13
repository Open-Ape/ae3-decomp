#include "common.h"
#include "m2c_macros.h"

s32 func_00236948();                                /* extern */

f32 func_0030EBFC(void *arg0) {
    f32 var_f0;

    if (func_00236948() != 0) {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x358) * 1.25f;
    } else {
        var_f0 = M2C_FIELD(arg0, f32 *, 0x358);
    }
    return var_f0;
}
