#include "common.h"
#include "m2c_macros.h"

s32 func_00105CF4();                                /* extern */
M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */
s32 func_001C5D14(s32, s32);                        /* extern */

void func_00105DC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_s2;

    temp_s2 = func_00105CF4(arg0, arg1, arg2);
    func_00105A28(func_001C5D14(arg1, arg3) + 0x20, temp_s2);
}
