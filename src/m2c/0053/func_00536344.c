#include "common.h"
#include "m2c_macros.h"

void func_00536344(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x18);
    if (M2C_FIELD(arg0, f32 *, 0x1C) <= temp_f1) {
        M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0x18) = (f32) (temp_f1 + 1.0f);
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0x24);
    if (M2C_FIELD(arg0, f32 *, 0x28) <= temp_f1_2) {
        M2C_FIELD(arg0, f32 *, 0x24) = 0.0f;
        return;
    }
    M2C_FIELD(arg0, f32 *, 0x24) = (f32) (temp_f1_2 + 1.0f);
}
