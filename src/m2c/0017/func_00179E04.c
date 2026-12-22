#include "common.h"
#include "m2c_macros.h"

void func_0017F9C8(void *, const s128 *, f32);                         /* extern */

void func_00179E04(void *arg0, s32 arg1, s32 arg2, f32 argf0) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    func_0017F9C8(arg0, arg2, argf0);
}
