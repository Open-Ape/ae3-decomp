#include "common.h"
#include "m2c_macros.h"

s32 func_003B3CE0(s32, s32);                        /* extern */
M2C_UNK memcpy(s32, s32, s32);               /* extern */

s32 func_003AF680(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    M2C_FIELD(arg0, s32 *, 0x18) = arg1;
    if (arg1 != 0) {
        temp_v0 = func_003B3CE0(M2C_FIELD(arg0, s32 *, 0x38), arg1 * 2);
        memcpy(temp_v0, arg2, arg1 << 5);
        M2C_FIELD(arg0, s32 *, 0x1C) = temp_v0;
    } else {
        M2C_FIELD(arg0, s32 *, 0x1C) = 0;
    }
    return 0;
}
