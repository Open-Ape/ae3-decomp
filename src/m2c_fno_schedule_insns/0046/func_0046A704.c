/* matching device: -fno-schedule-insns for instruction scheduling and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void func_001043E8();
void func_00104470();
void func_0010EFE0();
void func_00203244();
void func_00277118(s32, M2C_UNK, f32);
extern M2C_UNK D_006BD298;

void func_0046A704(void *arg0) {
    s32 var_s2;
    void *temp_s0;
    void *temp_s0_2;

    var_s2 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_s2 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_s2) {
    case 0:
        func_00104470(arg0, 1);
        temp_s0 = M2C_FIELD(arg0, void **, 0x134);
        if (M2C_FIELD(temp_s0, s32 *, 0x58) != 2) {
            func_0010EFE0(M2C_FIELD(temp_s0, s32 *, 0xE0), &D_006BD298);
            func_00277118(M2C_FIELD(temp_s0, s32 *, 0xE0), 0, -0.1f);
            func_001043E8(temp_s0, 2, 1);
        }
        M2C_FIELD(arg0, f32 *, 0x6C) = 1.5f;
        return;
    case -1:
        break;
    case 1:
        func_001043E8(M2C_FIELD(arg0, void **, 0x13C), 5, 1);
        temp_s0_2 = M2C_FIELD(arg0, void **, 0x138);
        if (M2C_FIELD(temp_s0_2, u8 *, 0x12B) != 0) {
            func_00203244(0);
            M2C_FIELD(temp_s0_2, s8 *, 0x128) = (s8) var_s2;
            M2C_FIELD(temp_s0_2, u8 *, 0x12B) = 0U;
            M2C_FIELD(temp_s0_2, s32 *, 0x124) = 0;
        }
        func_00104470(arg0, 1);
        return;
    }
}
