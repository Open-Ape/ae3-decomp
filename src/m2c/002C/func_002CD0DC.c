#include "common.h"
#include "m2c_macros.h"

void func_0038F028(s32, s32, f32);               /* extern */

s32 func_002CD0DC(s32 arg0, void *arg1) {
    s32 temp_t7;
    s32 var_s1;
    s32 var_v0;
    void *var_s0;

    var_s0 = arg1;
    var_s1 = 3;
    func_0038F028(arg0, M2C_FIELD(arg1, s32 *, 0), (f32) M2C_FIELD(arg1, s32 *, 8));
    temp_t7 = M2C_FIELD(var_s0, s32 *, 8) + 1;
    M2C_FIELD(var_s0, s32 *, 8) = temp_t7;
    var_v0 = 1;
    if (temp_t7 > var_s1) {
        M2C_FIELD(var_s0, s32 *, 8) = var_s1;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
