#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0033CD88(s32, M2C_UNK);                /* extern */
s32 func_00344E14(s32);                             /* extern */
extern void *D_00697158;

void func_00590EC0(void *arg0) {
    s32 temp_s0;
    s32 temp_t7;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x1A4) - 1;
    M2C_FIELD(arg0, s32 *, 0x1A4) = temp_t7;
    if (temp_t7 == 0) {
        M2C_FIELD(D_00697158, s8 *, 0x133) = 1;
    }
    if (func_00344E14(temp_s0) != 0) {
        func_0033CD88(temp_s0, 8);
    }
}
