#include "common.h"
#include "m2c_macros.h"

void func_002AFF08(void *arg0) {
    f32 temp_f0;
    s32 temp_t7;
    s32 temp_t7_2;

    temp_f0 = M2C_FIELD(arg0, f32 *, 0x18) * 1.13f;
    M2C_FIELD(arg0, u8 *, 0x15) = (u8) M2C_FIELD(arg0, u8 *, 0x14);
    M2C_FIELD(arg0, f32 *, 0x18) = temp_f0;
    if (temp_f0 >= 1.0f) {
        M2C_FIELD(arg0, f32 *, 0x18) = 1.0f;
    }
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x10);
    temp_t7_2 = temp_t7 + 1;
    M2C_FIELD(arg0, s32 *, 0x10) = temp_t7_2;
    if (temp_t7_2 >= 0xA) {
        M2C_FIELD(arg0, s32 *, 0x10) = (s32) (temp_t7 - 9);
    }
}
