#include "common.h"
#include "m2c_macros.h"

f32 func_00105A18(s32, s32);                    /* extern */
s32 func_00105C74(s32, s32, f32);                                /* extern */
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_001C55B4(s32, s32);                        /* extern */

f32 func_00105D78(s32 arg0, s32 arg1, s32 arg2, f32 value) {
    s32 temp_s2;

    temp_s2 = func_00105C74(arg0, arg1, value);
    return func_00105A18(func_001C55B4(arg0, arg2) + 0x24, temp_s2);
}
