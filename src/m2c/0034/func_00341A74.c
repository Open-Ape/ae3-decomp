#include "common.h"
#include "m2c_macros.h"

s32 func_00341AA0();                                /* extern */
M2C_UNK func_0035127C(s32, s32);                    /* extern */

s32 func_00341A74(s32 arg0) {
    return func_0035127C(arg0, func_00341AA0(arg0));
}
