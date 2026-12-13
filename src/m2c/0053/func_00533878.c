#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002B5508(void *);                      /* extern */
s32 func_0038AA78(M2C_UNK *, M2C_UNK);              /* extern */
extern M2C_UNK D_00699D38;

void func_00533878(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    u32 temp_t7;
    void *temp_a0;

    if (func_0038AA78(&D_00699D38, 0) == 0xA) {
        M2C_FIELD(arg0, u8 *, 0xB1) = (u8) (M2C_FIELD(arg0, u8 *, 0xB1) ^ 1);
    }
    func_002B5508(arg0);
    temp_f0 = M2C_FIELD(arg0, f32 *, 0xC0) + 1.0f;
    M2C_FIELD(arg0, f32 *, 0xC0) = temp_f0;
    if (temp_f0 >= 241.0f) {
        M2C_FIELD(arg0, f32 *, 0xC0) = (f32) (temp_f0 - 241.0f);
    }
    temp_f0_2 = M2C_FIELD(arg0, f32 *, 0xC4) + 1.0f;
    M2C_FIELD(arg0, f32 *, 0xC4) = temp_f0_2;
    if (temp_f0_2 >= 61.0f) {
        M2C_FIELD(arg0, f32 *, 0xC4) = (f32) (temp_f0_2 - 61.0f);
    }
    temp_a0 = M2C_FIELD(arg0, void **, 0x60);
    if (M2C_FIELD(temp_a0, u8 *, 0x48) != 0) {
        temp_t7 = M2C_FIELD(temp_a0, u32 *, 0x4C) + 0x202020;
        M2C_FIELD(temp_a0, u32 *, 0x4C) = temp_t7;
        if (temp_t7 > 0x80808080U) {
            M2C_FIELD(temp_a0, u32 *, 0x4C) = 0x80808080U;
        }
    }
}
