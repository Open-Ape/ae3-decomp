#include "common.h"
#include "m2c_macros.h"

void func_00276240(void *, s128, f32);                /* extern */

void func_00117DCC(s32 arg0, s32 arg1, s128 arg2, f32 argf0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(((arg1 * 0x10) + arg0), s32 *, 0xC);
    if (temp_t7 != 0) {
        func_00276240(temp_t7, arg2, argf0);
    }
}
