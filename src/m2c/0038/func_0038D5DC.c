#include "common.h"
#include "m2c_macros.h"

s32 func_0038D5DC(s32 **arg0) {
    s32 *temp_a0;
    s32 var_v0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = (*temp_a0 & 0xFFFFFF) == 0x736975;
    }
    return var_v0;
}
