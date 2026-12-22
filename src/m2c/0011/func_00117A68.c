#include "common.h"
#include "m2c_macros.h"

void func_00276538(s32, s128);                /* extern */

void func_00117A68(s32 arg0, s32 arg1, s128 arg2) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC);
    if (temp_t7 != 0) {
        func_00276538(temp_t7, arg2);
    }
}
