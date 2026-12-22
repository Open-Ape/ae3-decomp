#include "common.h"
#include "m2c_macros.h"

struct Name;

s32 func_00310358(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(arg0, s32 *, 0x34) != 0) && (M2C_FIELD(arg0, s32 *, 0x30) != 0)) {
        var_v0 = M2C_FIELD(arg0, s32 *, 0x40) == 0;
    }
    return var_v0;
}
