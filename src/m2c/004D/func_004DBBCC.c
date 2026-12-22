#include "common.h"
#include "m2c_macros.h"

s32 func_0037A8AC();                             /* extern */

void func_004DBBCC(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (M2C_FIELD(arg0, u8 *, 0x440) != 0 && func_0037A8AC(arg1) != 0) {
        M2C_FIELD(arg0, s8 *, 0x430) = 1;
        M2C_FIELD(arg0, s32 *, 0x438) = arg1;
        M2C_FIELD(arg0, s32 *, 0x43C) = arg3;
    }
}
