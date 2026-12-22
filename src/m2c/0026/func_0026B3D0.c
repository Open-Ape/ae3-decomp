#include "common.h"
#include "m2c_macros.h"

s32 func_0026A974(s32);                             /* extern */

s32 func_0026B3D0(void *arg0) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x110);
    if (temp_t7 != 0) {
        var_v0 = func_0026A974(temp_t7);
    }
    return var_v0;
}
