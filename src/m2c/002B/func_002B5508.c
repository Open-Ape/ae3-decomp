#include "common.h"
#include "m2c_macros.h"

void func_002B5508(void *arg0) {
    f32 temp_f1;
    f32 temp_f2;
    f32 temp_f2_2;

    if ((M2C_FIELD(arg0, u8 *, 0x1C) != 0) && (M2C_FIELD(arg0, s32 *, 0x20) == 1)) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x28) + M2C_FIELD(arg0, f32 *, 0x2C);
        M2C_FIELD(arg0, f32 *, 0x28) = temp_f1;
        if (M2C_FIELD(arg0, u8 *, 0x25) != 0) {
            temp_f2 = M2C_FIELD(arg0, f32 *, 0x38);
            if (temp_f2 <= temp_f1) {
                M2C_FIELD(arg0, f32 *, 0x28) = (f32) ((M2C_FIELD(arg0, f32 *, 0x34) + temp_f1) - temp_f2);
            }
        } else {
            temp_f2_2 = M2C_FIELD(arg0, f32 *, 0x30);
            if (temp_f2_2 <= temp_f1) {
                M2C_FIELD(arg0, s32 *, 0x20) = 0;
                M2C_FIELD(arg0, f32 *, 0x28) = (f32) (temp_f2_2 - 1.0f);
            }
        }
    }
}
