#include "common.h"
#include "m2c_macros.h"

void func_00443960(void *arg0) {
    f32 temp_f1;
    s32 var_t6;
    void *var_t7;

    var_t6 = 7;
    var_t7 = arg0;
    do {
        temp_f1 = M2C_FIELD(var_t7, f32 *, 0x168);
        var_t6 -= 1;
        if (temp_f1 > 0.0f) {
            M2C_FIELD(var_t7, f32 *, 0x168) = (f32) (temp_f1 - M2C_FIELD(arg0, f32 *, 0x120));
        }
        var_t7 += 4;
    } while (var_t6 >= 0);
}
