#include "common.h"
#include "m2c_macros.h"

s32 func_0033A430(s32);                             /* extern */
s32 func_0033A6D4(s32, s32);                        /* extern */
M2C_UNK func_00441F40(s32);                         /* extern */
M2C_UNK func_00441F70(s32, s32, s32);               /* extern */

s32 func_0033A868(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = func_0033A430(arg1);
    temp_s0 = func_0033A6D4(arg1, arg2);
    func_00441F40(arg0);
    func_00441F70(arg0, temp_s3, temp_s0);
    return arg0;
}
