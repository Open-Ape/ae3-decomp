#include "common.h"
#include "m2c_macros.h"

s32 func_0026345C(void *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = arg0 + 0x70;
    if (arg1 != 0xFFFF) {
        var_v0 = M2C_FIELD(arg0, s32 *, 0x5C) + (arg1 * 0x30);
    }
    return var_v0;
}
