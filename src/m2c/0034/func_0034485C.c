#include "common.h"
#include "m2c_macros.h"

s32 func_003447B0(s32);                             /* extern */
s32 func_003448CC(s32, s32, s128, M2C_UNK);         /* extern */

s32 func_0034485C(s32 arg0, s32 arg1, s128 arg2) {
    s32 var_t7;

    if ((func_003447B0(arg1) == -1) || (var_t7 = 1, (func_003448CC(arg0, arg1, arg2, 1) == 0))) {
        var_t7 = 0;
    }
    return var_t7;
}
