#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635484;

f32 func_004EA74C(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x274) + (1.00000000f / (D_00635484 * M2C_FIELD(arg0, f32 *, 0x278)));
    M2C_FIELD(arg0, f32 *, 0x274) = temp_f1;
    if (1.00000000f < temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x274) = (f32) 1.00000000f;
        M2C_FIELD(arg0, s8 *, 0x27c) = 0;
    } else if (temp_f1 < 0.0f) {
        M2C_FIELD(arg0, s8 *, 0x27c) = 0;
        M2C_FIELD(arg0, f32 *, 0x274) = 0.0f;
    }
    return M2C_FIELD(arg0, f32 *, 0x274);
}
