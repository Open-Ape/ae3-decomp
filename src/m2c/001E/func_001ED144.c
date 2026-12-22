#include "common.h"
#include "m2c_macros.h"

s64 func_001ED144(void *arg0, s64 arg1) {
    s64 var_v0;

    var_v0 = arg1;
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        var_v0 = M2C_FIELD(arg0, s64 *, 0);
    }
    return var_v0;
}
