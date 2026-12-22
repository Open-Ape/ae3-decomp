#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 DIntr();                                /* extern */
M2C_UNK func_0043FBF0();                            /* extern */
s32 func_00102C68(s32 arg1, s32 arg2, s32);         /* static */

s32 func_001017C4(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_s0;
    s32 temp_s3;

    temp_s3 = DIntr();
    temp_s0 = func_00102C68(arg0, arg1, arg2);
    if (temp_s3 != 0) {
        func_0043FBF0();
    }
    return temp_s0;
}
