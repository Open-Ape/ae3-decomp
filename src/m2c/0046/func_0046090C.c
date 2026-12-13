#include "common.h"
#include "m2c_macros.h"

extern f32 D_00635488;

void func_0046090C(void *arg0) {
    f32 temp_f1;

    M2C_FIELD(arg0, s8 *, 0xE) = 0;
    if (M2C_FIELD(arg0, u8 *, 0x14) != 0) {
        temp_f1 = M2C_FIELD(arg0, f32 *, 0x10) + D_00635488;
        M2C_FIELD(arg0, f32 *, 0x10) = temp_f1;
        if (temp_f1 >= 2.5f) {
            M2C_FIELD(arg0, f32 *, 0x10) = 0.0f;
            M2C_FIELD(arg0, s8 *, 0xE) = 1;
        }
    }
}
