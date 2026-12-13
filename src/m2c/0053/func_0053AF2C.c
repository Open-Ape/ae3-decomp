#include "common.h"
#include "m2c_macros.h"

void func_0053AF2C(void *arg0) {
    f32 temp_f0;
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;

    temp_f0 = M2C_FIELD(*M2C_FIELD(arg0, void ***, 0), f32 *, 8);
    if (M2C_FIELD(arg0, u8 *, 8) != 0) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 4);
        if (!((temp_f0 - 1.0f) <= temp_f1)) {
            var_f0 = temp_f1 + 1.0f;
            /* Duplicate return node #5. Try simplifying control flow for better match */
            M2C_FIELD(arg0, f32 *, 4) = var_f0;
            return;
        }
        M2C_FIELD(arg0, f32 *, 4) = 0.0f;
        return;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 4);
    var_f0 = temp_f0 - 1.0f;
    if (!(var_f0 <= temp_f1_2)) {
        var_f0 = temp_f1_2 + 1.0f;
    }
    M2C_FIELD(arg0, f32 *, 4) = var_f0;
}
