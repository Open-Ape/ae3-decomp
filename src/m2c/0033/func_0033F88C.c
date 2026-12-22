#include "common.h"
#include "m2c_macros.h"

s32 func_00325370();              /* extern */
void *func_0033F144(void *);                             /* extern */

s32 func_0033F88C(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;
    s32 var_s2;
    s32 var_v0;

    var_s0 = arg1 & 0xFF;
    var_s1 = arg2;
    var_s2 = arg3;
    temp_v0 = (s32)func_0033F144(M2C_FIELD(arg0, void **, 4));
    if (temp_v0 != 0) {
        var_v0 = func_00325370(temp_v0, var_s0, var_s1, var_s2);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
