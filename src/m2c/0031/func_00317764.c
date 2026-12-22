#include "common.h"
#include "m2c_macros.h"

s32 *func_00238BF8();                               /* extern */
struct Name;

s32 func_00317764(u128 arg0) {
    s32 *temp_v0;
    s32 var_t7;

    temp_v0 = func_00238BF8(arg0);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        var_t7 = *temp_v0 == 1;
    }
    return var_t7;
}
