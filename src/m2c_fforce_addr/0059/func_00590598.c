/* matching device: -Os -G0 -fforce-addr preserves instruction ordering and register allocation. */
#include "common.h"
#include "m2c_macros.h"

void * func_0016533C();
void func_00165578();
void func_002464B0(s32, M2C_UNK *, f32, f32);
s32 func_0033F318();
void *func_00344E88();
void func_00349B2C();
void func_0035AB88();
extern f32 D_00635484;
extern M2C_UNK D_0070C110;
extern M2C_UNK D_0070C408;
extern M2C_UNK D_0070C420;
extern M2C_UNK D_00741CE0;

s32 func_00590598(void *arg0) {
    u8 sp[0x30] __attribute__((aligned(16)));
    s32 temp_s2;
    s32 temp_s5;
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_v0;
    void *temp_s0;
    void *temp_s4;
    void *temp_v0;
    void *temp_v0_2;

    temp_s4 = M2C_FIELD(arg0, void **, 0x20);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x58) - 1;
    M2C_FIELD(arg0, s32 *, 0x58) = temp_t7;
    temp_s5 = (s32)temp_s4 + 0x3D0;
    if (temp_t7 == 0) {
        temp_v0 = func_00344E88(temp_s4);
        temp_s0 = temp_v0;
        temp_s2 = (s32)temp_v0 + 0x30;
        func_0035AB88((sp + 0x10), &D_0070C110);
        func_00165578(sp, (sp + 0x10), M2C_FIELD(temp_s0, s128 *, 0x30));
        temp_v0_2 = func_0016533C(sp);
        M2C_FIELD(temp_v0_2, s32 *, 4) = 0;
        M2C_FIELD(temp_v0_2, s32 *, 0) = -1;
        M2C_FIELD(func_0016533C(sp), s32 *, 8) = temp_s2;
        func_002464B0(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s4, void **, 0x2E4), void **, 4), s32 *, 8), &D_00741CE0, 1.0f, 1.0f);
#ifndef VERSION_SCPS_15096
        M2C_FIELD(M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s4, void **, 0x2E4), void **, 4), void **, 8), s32 *, 0x24) = 0;
#endif
        func_00349B2C(temp_s5, &D_0070C408);
        func_00349B2C(temp_s5, &D_0070C420);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0xA4) = (s32) (D_00635484 * 600.49994f * 0.016666666f);
    }
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x68) - 1;
    M2C_FIELD(arg0, s32 *, 0x68) = temp_t7_2;
    if (temp_t7_2 == 0) {
        var_v0 = func_0033F318(temp_s4, 6, 0);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
