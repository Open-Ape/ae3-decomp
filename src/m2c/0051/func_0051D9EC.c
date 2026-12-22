#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0051DE8C(s32, s32, s32, M2C_UNK);      /* extern */

s32 func_0051D9EC(void *arg0, s32 arg1) {
    s32 temp_t6;
    s32 temp_t7;

    temp_t7 = arg1 + 0x90;
    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != temp_t6) {
        func_0051DE8C(temp_t7, temp_t6, arg1, 0);
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - 0x90);
    return arg1;
}
