#include "common.h"
#include "m2c_macros.h"

void *func_00207F78();
void *func_00290F68();
s32 func_0029105C();
void func_0038D9CC();
void func_0038DAC8();
s32 func_0038E4BC();
void func_0038EBB8(s32, f32, f32);
void func_0038EC34(s32, s8, f32, f32);
extern M2C_UNK D_006F2F00;

void func_005363A0(void *arg0) {
    f32 temp_f1;
    f32 temp_f1_2;
    f32 var_f0;

    func_0038D9CC(M2C_FIELD(arg0, s32 *, 0), 8);
    func_0038EBB8(M2C_FIELD(arg0, s32 *, 0), 0.4f - (M2C_FIELD(arg0, f32 *, 8) * 0.4f), 0.0f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s8 *, 4), (M2C_FIELD(arg0, f32 *, 8) * 0.4f) + -0.4f, 0.0f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s8 *, 5), (M2C_FIELD(arg0, f32 *, 8) * 0.4f) + -0.4f, 0.0f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s8 *, 6), (M2C_FIELD(arg0, f32 *, 8) * 0.4f) + -0.4f, 0.0f);
    func_0038EC34(M2C_FIELD(arg0, s32 *, 0), M2C_FIELD(arg0, s8 *, 7), (M2C_FIELD(arg0, f32 *, 8) * 0.4f) + -0.4f, 0.0f);
    temp_f1 = M2C_FIELD(arg0, f32 *, 8);
    if (temp_f1 > 1.0f) {
        M2C_FIELD(arg0, u8 *, 0x10) = 1U;
        var_f0 = temp_f1 - M2C_FIELD(arg0, f32 *, 0xC);
        goto block_2;
    }
    if (temp_f1 < 1.0f) {
        var_f0 = temp_f1 + M2C_FIELD(arg0, f32 *, 0xC);
block_2:
        M2C_FIELD(arg0, f32 *, 8) = var_f0;
    }
    temp_f1_2 = M2C_FIELD(arg0, f32 *, 0xC) * 0.86f;
    M2C_FIELD(arg0, f32 *, 0xC) = temp_f1_2;
    if (M2C_FIELD(arg0, u8 *, 0x10) != 0) {
        M2C_FIELD(arg0, f32 *, 0xC) = (f32) (temp_f1_2 * 0.56f);
    }
    if (!(func_0029105C(M2C_FIELD(func_00290F68(func_00207F78()), s32 *, 0x68)) & 0xFF)) {
        return;
    }
    func_0038DAC8(M2C_FIELD(arg0, s32 *, 0), func_0038E4BC(M2C_FIELD(arg0, s32 *, 0), &D_006F2F00), 8);
}
