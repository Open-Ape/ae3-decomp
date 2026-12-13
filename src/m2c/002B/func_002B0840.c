#include "common.h"
#include "m2c_macros.h"








void func_002B0840(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    u32 temp_t5;

    temp_t5 = M2C_FIELD(arg0, u32 *, 0);
    switch (temp_t5) {
    case 2:
    case 5:
        break;
    case 0:
        temp_f0 = M2C_FIELD(arg0, f32 *, 0x24) * (0.639999986f);
        M2C_FIELD(arg0, f32 *, 0x24) = temp_f0;
        if (temp_f0 <= (0.00999999978f)) {
            M2C_FIELD(arg0, f32 *, 0x24) = 0.0f;
        }
        break;
    case 1:
    case 3:
    case 4:
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 0x24) * (1.86000001f);
        M2C_FIELD(arg0, f32 *, 0x24) = temp_f0_2;
        if ((1.0f) <= temp_f0_2) {
            M2C_FIELD(arg0, f32 *, 0x24) = (f32) (1.0f);
        }
        break;
    }
    temp_f1 = M2C_FIELD(arg0, f32 *, 0x28) - (0.360000014f);
    M2C_FIELD(arg0, f32 *, 0x28) = temp_f1;
    if (temp_f1 <= 0.0f) {
        M2C_FIELD(arg0, s8 *, 0x2C) = 1;
        M2C_FIELD(arg0, f32 *, 0x28) = (f32) (temp_f1 + (3.1400001f));
    }
    M2C_FIELD(arg0, u32 *, 4) = temp_t5;
}
