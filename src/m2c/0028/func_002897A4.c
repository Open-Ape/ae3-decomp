#include "common.h"
#include "m2c_macros.h"

s32 func_002897A4(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        var_v0 = M2C_FIELD(arg0, s32 *, 0x18);
    }
    return var_v0;
}
