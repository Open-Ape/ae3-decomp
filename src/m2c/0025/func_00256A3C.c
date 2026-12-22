#include "common.h"
#include "m2c_macros.h"

s32 func_00256A3C(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0xC) == 0) {
        M2C_FIELD(arg0, s8 *, 0x10) = 0;
        M2C_FIELD(arg0, s32 *, 0xC) = 2;
        var_v0 = 1;
    }
    return var_v0;
}
