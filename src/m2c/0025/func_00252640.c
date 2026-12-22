#include "common.h"
#include "m2c_macros.h"

u8 func_0024F54C();
u8 func_00252640(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 var_v0;

    var_v0 = 0;
    if (arg1 >= 0) {
        var_v0 = func_0024F54C(M2C_FIELD((u8 *)arg0 + (arg1 << 2), void **, 0x4C), arg2, arg3, (arg4) & 0xFF);
    }
    return var_v0;
}
