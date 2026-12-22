#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635484;

f32 func_004DFE5C(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x838) + (1.00000000f / (D_00635484 * M2C_FIELD(arg0, f32 *, 0x83c)));
    M2C_FIELD(arg0, f32 *, 0x838) = temp_f1;
    if (1.00000000f < temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x838) = (f32) 1.00000000f;
        M2C_FIELD(arg0, s8 *, 0x840) = 0;
    } else if (temp_f1 < 0.0f) {
        M2C_FIELD(arg0, s8 *, 0x840) = 0;
        M2C_FIELD(arg0, f32 *, 0x838) = 0.0f;
    }
    return M2C_FIELD(arg0, f32 *, 0x838);
}
