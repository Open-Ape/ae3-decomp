#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00514150(s32, s32, s32, M2C_UNK);      /* extern */

s32 func_005140F4(void *arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_t7;

    temp_t7 = arg1 + 0x40;
    temp_t6 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7 != temp_t6) {
        func_00514150(temp_t7, temp_t6, arg1, 0);
    }
    M2C_FIELD(arg0, s32 *, 8) = (s32) (M2C_FIELD(arg0, s32 *, 8) - 0x40);
    return arg1;
}
