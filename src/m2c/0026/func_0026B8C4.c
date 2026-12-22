#include "common.h"
#include "m2c_macros.h"

s32 func_003A75A0(s32, s32);                        /* extern */

s32 func_0026B8C4(void *arg0, s32 arg1, s32 arg2) {
    if (M2C_FIELD(arg0, s32 *, 0x28) == 0) {
        return func_003A75A0(M2C_FIELD((M2C_FIELD(arg0, s32 *, 0x3C) + (arg1 << 7)), s32 *, 4), arg2);
    }
    return 0;
}
