#include "common.h"
#include "m2c_macros.h"

s32 func_001DA1D4(void *arg0) {
    s32 var_v0;

    var_v0 = M2C_FIELD(arg0, s32 *, 0xC);
    if (var_v0 == 0) {
        var_v0 = M2C_FIELD(arg0, s32 *, 4);
    }
    return var_v0;
}
