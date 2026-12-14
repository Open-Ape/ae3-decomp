#include "common.h"
#include "m2c_macros.h"
s32 func_0035E4E4();
extern f32 D_00635488;

s32 func_0010B37C(void *arg0) {
    f32 temp_f0;
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 1;
    temp_f0 = M2C_FIELD(arg0, f32 *, 4) + D_00635488;
    M2C_FIELD(arg0, f32 *, 4) = temp_f0;
    if (!(1e+01f <= temp_f0)) {
        temp_t7 = M2C_FIELD(arg0, s32 *, 0);
        if (temp_t7 >= 0) {
            var_v0 = func_0035E4E4(temp_t7, 1);
        } else {
            var_v0 = 0;
        }
    }
    return var_v0;
}
