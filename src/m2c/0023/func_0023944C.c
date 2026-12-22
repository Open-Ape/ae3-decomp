#include "common.h"
#include "m2c_macros.h"

extern s128 D_006E9C10;

s32 func_0023944C(void **arg0, s32 arg1) {
    s32 var_s0;
    s32 var_t7;
    void *temp_v0;

    var_s0 = arg1;
    temp_v0 = M2C_FIELD(*arg0, void *(**)(void *, s128), 8)(arg0, D_006E9C10);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        M2C_FIELD(temp_v0, s32 *, 0x10) = var_s0;
        var_t7 = 1;
    }
    return var_t7;
}
