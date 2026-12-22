#include "common.h"
#include "m2c_macros.h"

s32 func_00238988(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, u8 *, 8) == 0) {
        var_v0 = M2C_FIELD(arg0, s32 *, 4) != 0;
    }
    return var_v0;
}
