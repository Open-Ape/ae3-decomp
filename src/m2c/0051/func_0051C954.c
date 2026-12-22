#include "common.h"
#include "m2c_macros.h"

M2C_UNK memmove(void *, s32, s32);            /* extern */

void *func_0051C954(void *arg0, void *arg1) {
    s32 temp_t6;
    s32 temp_t7;

    temp_t7 = arg1 + 4;
    temp_t6 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != temp_t6) {
        memmove(arg1, temp_t7, temp_t6 - temp_t7);
    }
    M2C_FIELD(arg0, s32 *, 4) = (s32) (M2C_FIELD(arg0, s32 *, 4) - 4);
    return arg1;
}
