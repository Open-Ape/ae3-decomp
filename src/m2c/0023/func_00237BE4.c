#include "common.h"
#include "m2c_macros.h"

s32 func_0041B8B0(s32);                             /* extern */
M2C_UNK memcpy(s32, s32, s32);               /* extern */

void func_00237BE4(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    temp_v0 = func_0041B8B0(arg2);
    M2C_FIELD(arg0, s32 *, 4) = arg2;
    M2C_FIELD(arg0, s32 *, 0) = temp_v0;
    memcpy(temp_v0, arg1, arg2);
}
