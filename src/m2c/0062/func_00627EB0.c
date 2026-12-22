#include "common.h"
#include "m2c_macros.h"

s32 func_0042B0D8();             /* extern */
s32 func_0042CE60();                             /* extern */

s32 func_00627EB0(void **arg0, s32 arg1) {
    s32 var_s0;
    s32 var_v0;
    void *temp_a0;
    void *var_s1;

    var_s0 = arg1;
    temp_a0 = *arg0;
    var_s1 = M2C_FIELD(temp_a0, void **, -0xC);
    var_v0 = func_0042B0D8(temp_a0, arg1, var_s1);
    if (var_v0 == 0) {
        var_v0 = var_s1 - func_0042CE60(var_s0);
    }
    return var_v0;
}
