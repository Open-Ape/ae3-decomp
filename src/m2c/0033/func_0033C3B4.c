#include "common.h"
#include "m2c_macros.h"

s32 func_0033A978(s32);                             /* extern */

s32 func_0033C3B4(void *arg0) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 4);
    if (temp_t7 != 0) {
        var_v0 = func_0033A978(temp_t7);
    }
    return var_v0;
}
