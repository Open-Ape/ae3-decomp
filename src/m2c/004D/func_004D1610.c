#include "common.h"
#include "m2c_macros.h"

void func_0038D9CC(void *, s32);
void func_0038EBB8(void *, f32, f32);
void func_0038EFC8(s32, f32);
M2C_UNK func_0038DAC8(void *, s32, M2C_UNK);        /* extern */

void func_004D1610(void *arg0) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f1;
    f32 limit;

    func_0038D9CC(M2C_FIELD(arg0, void **, 0), 8);
    limit = M2C_FIELD(arg0, f32 *, 0x10);
    temp_f1 = M2C_FIELD(arg0, f32 *, 0xC);
    if (limit <= temp_f1) {
        M2C_FIELD(arg0, f32 *, 0xC) = 0.0f;
    } else {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f1 + 1.0f);
    }
    func_0038EFC8((s32) M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, f32 *, 0xC));
    func_0038EBB8(M2C_FIELD(arg0, void **, 0), 0.001f - M2C_FIELD(arg0, f32 *, 8), 0.0f);
    if (M2C_FIELD(arg0, u8 *, 4) != 0) {
        temp_f0 = M2C_FIELD(arg0, f32 *, 8) * 0.86f;
        M2C_FIELD(arg0, f32 *, 8) = temp_f0;
        if (temp_f0 <= 0.001f) {
            M2C_FIELD(arg0, f32 *, 8) = 0.001f;
        }
    } else {
        temp_f0_2 = M2C_FIELD(arg0, f32 *, 8) * 1.92f;
        M2C_FIELD(arg0, f32 *, 8) = temp_f0_2;
        if (temp_f0_2 >= 0.5f) {
            M2C_FIELD(arg0, f32 *, 8) = 0.5f;
        }
    }
    if (M2C_FIELD(arg0, u8 *, 0x14) != 0) {
        return;
    }
    func_0038DAC8(M2C_FIELD(arg0, void **, 0), M2C_FIELD(arg0, s32 *, 0x18), 8);
}
