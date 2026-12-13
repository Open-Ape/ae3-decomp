#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002C6484(void *);
M2C_UNK func_002C773C(void *, s32, f32);
extern f32 D_00635488;

void func_002C90A0(void *arg0) {
    f32 temp_f1;

    temp_f1 = M2C_FIELD(arg0, f32 *, 0x23C);
    if (temp_f1 == 0.0f) {
        M2C_FIELD(arg0, f32 *, 0x22C) = 0.05f;
    }
    M2C_FIELD(arg0, f32 *, 0x23C) = (f32) (temp_f1 + D_00635488);
    func_002C6484(arg0);
    func_002C773C(arg0, 0x03030303, 0.3f);
    if (M2C_FIELD(arg0, f32 *, 0x23C) > 3.0f) {
        M2C_FIELD(arg0, f32 *, 0x22C) = 0.2f;
        M2C_FIELD(arg0, s32 *, 0x288) = 0xD;
        M2C_FIELD(arg0, f32 *, 0x268) = 0.8f;
        M2C_FIELD(arg0, f32 *, 0x26C) = -1.0f;
        M2C_FIELD(arg0, f32 *, 0x23C) = 0.0f;
    }
}
