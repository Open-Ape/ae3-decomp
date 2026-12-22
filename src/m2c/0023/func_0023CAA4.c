#include "common.h"
#include "m2c_macros.h"

s32 func_0023CAA4(void *arg0, s32 arg1) {
    s32 var_v0;

    var_v0 = -1;
    if (arg1 < M2C_FIELD(arg0, s32 *, 0xC)) {
        var_v0 = M2C_FIELD(((arg1 * 4) + arg0), s32 *, 0x10);
    }
    return var_v0;
}
