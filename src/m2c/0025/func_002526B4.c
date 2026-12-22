#include "common.h"
#include "m2c_macros.h"

s32 func_002526B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 var_v0;

    var_v0 = 0;
    if (arg1 < 0) {
        goto block_2;
    }
    var_v0 = func_0024F74C(M2C_FIELD((u8 *)arg0 + (arg1 << 2), void **, 0x4C), arg2, arg3);
block_2:
    return var_v0;
}
