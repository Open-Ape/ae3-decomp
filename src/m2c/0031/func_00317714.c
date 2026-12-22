#include "common.h"
#include "m2c_macros.h"

struct Name;
s32 func_003168A0(s32);                             /* extern */

s32 func_00317714(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, s32 *, 0x40) == 0) {
        var_v0 = func_003168A0(M2C_FIELD(arg0, s32 *, 0x20));
    }
    return var_v0;
}
