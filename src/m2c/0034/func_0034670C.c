#include "common.h"
#include "m2c_macros.h"

s32 func_00350988();                                /* extern */

s32 func_0034670C(void *arg0) {
    s32 var_a0;
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(arg0, void **, 4) != NULL) {
        var_a0 = 0;
        if (func_00350988() == 0) {
            var_a0 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), s32 *, 0x10) == 6;
        }
        var_v0 = var_a0;
    }
    return var_v0;
}
