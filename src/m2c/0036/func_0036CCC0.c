#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_003E5C70();               /* extern */

s32 func_003E66A0(s32, s32, s32, s32);
void func_0036CCC0(s32 arg0, s32 arg1, s32 arg2) {
    if (func_003E66A0(arg0, arg1, arg2, 0) != 0) {
        func_003E5C70(arg0, 1);
    }
}
