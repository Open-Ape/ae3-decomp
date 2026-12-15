#include "common.h"
#include "m2c_macros.h"
void func_00581054(void *, u32);
extern f32 D_00635484;
extern M2C_UNK D_006B1CB8;

void func_003236A4(void *arg0, s32 arg1, u32 arg2) {
    M2C_FIELD(arg0, s32 *, 4) = arg1;
    M2C_FIELD(arg0, M2C_UNK **, 0) = &D_006B1CB8;
    func_00581054(arg0 + 8, arg2);
    f32 rate = D_00635484;
    M2C_FIELD(arg0, void **, 0x14) = 0;
    M2C_FIELD(arg0, s32 *, 0x10) = 0xE;
    M2C_FIELD(arg0, f32 *, 0x18) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x20) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x24) = 0.0f;
    M2C_FIELD(arg0, f32 *, 0x28) = 0.0f;
    M2C_FIELD(arg0, s32 *, 0x2C) = (s32) (rate * 60.499996f * 0.016666666f);
}
