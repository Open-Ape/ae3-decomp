#include "common.h"
#include "m2c_macros.h"

s32 func_00221668(s32);                             /* extern */

void func_00544608(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (func_00221668(arg1) != 0) {
        M2C_FIELD(arg0, s32 *, 0x1A4) = arg3;
    }
}
