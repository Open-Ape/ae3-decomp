#include "common.h"
#include "m2c_macros.h"

struct Name;

s32 func_003195C4(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 8) == 4) {
        var_v0 = 1;
        M2C_FIELD(arg0, s32 *, 8) = 3;
    }
    return var_v0;
}
