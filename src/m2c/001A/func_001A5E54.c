#include "common.h"
#include "m2c_macros.h"

void func_0017F138(void *, f32);
M2C_UNK func_001897B4(s32, M2C_UNK);
M2C_UNK func_0018B5E8(void *, M2C_UNK);
M2C_UNK func_002767F4(s32);
s32 func_00276B68(s32, void *, s32, s32, f32);
f32 func_002773D4(s32, M2C_UNK, M2C_UNK);
extern M2C_UNK D_006AC328;
extern s8 D_007340F0;
extern M2C_UNK *D_007340F8;

s32 func_001A5E54(void *arg0, s32 arg1) {
    f32 temp_f0;
    s32 temp_s0;

    if (D_007340F0 == 0) {
        D_007340F0 = 1;
        D_007340F8 = &D_006AC328;
    }
    temp_f0 = M2C_FIELD(arg0, f32 *, 0x3C0) - M2C_FIELD(arg0, f32 *, 0x2E0);
    M2C_FIELD(arg0, f32 *, 0x3C0) = temp_f0;
    if (temp_f0 <= 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x3C0) = 0.0f;
        func_001897B4(arg1, 2);
    } else {
        M2C_FIELD(arg0, M2C_UNK ***, 0x37C) = &D_007340F8;
        func_0017F138(arg0 + 0x35C, 0.5f);
        func_0018B5E8(arg0 + 0x380, 3);
        temp_s0 = M2C_FIELD(arg0, s32 *, 0xC);
        if (func_00276B68(temp_s0, M2C_FIELD(arg0, void **, 0x20) + 0x20, 0, 0, 0.0f) != 0) {
            func_002767F4(temp_s0);
        }
        func_002773D4(temp_s0, 0, 0);
    }
    return 0;
}
