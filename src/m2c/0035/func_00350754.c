#include "common.h"
#include "m2c_macros.h"

s32 func_00350754(void *arg0) {
    s32 *temp_t7;
    s32 temp_t6;
    s32 var_v0;

    temp_t7 = M2C_FIELD(arg0, s32 **, 0x40);
    var_v0 = 0;
    if ((temp_t7 != NULL) && ((temp_t6 = *temp_t7, (temp_t6 == 1)) || (temp_t6 == 3))) {
        var_v0 = 1;
    }
    return var_v0;
}
