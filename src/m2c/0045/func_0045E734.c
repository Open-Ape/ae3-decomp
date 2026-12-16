#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470();
f32 func_0010B0D4();
void func_0010B1F0();
void func_0010CD14();
void func_0010EFE0();
M2C_UNK func_0010F7A8(void *, M2C_UNK, f32);
s32 func_001651E4();
f32 func_002773D4();
extern M2C_UNK D_006BB688;

void func_0045E734(void *arg0) {
    f32 temp_f0;
    f32 temp_f20;
    f32 temp_f20_2;
    f32 temp_f21;
    s32 var_t6;
    void *temp_t7;
    void *temp_t7_2;
    void *first;
    void *second;

    temp_f21 = func_0010B0D4(0, 5) * 0.03333333f;
    temp_f20 = func_0010B0D4(0, 6) * 0.03333333f;
    var_t6 = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        var_t6 = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (var_t6) {
    case 0:
        if ((M2C_FIELD(arg0, s32 *, 0x58) - 1) != M2C_FIELD(arg0, s32 *, 0x5C)) {
            M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24) = temp_f21;
            func_0010CD14(arg0 + 0x870);
            func_0010CD14(arg0 + 0x950);
            func_0010EFE0(M2C_FIELD(arg0, void **, 0x124), &D_006BB688);
            func_0010F7A8(M2C_FIELD(arg0, void **, 0x124), 0, func_002773D4(M2C_FIELD(arg0, void **, 0x124), 0, 0));
        }
        func_00104470(arg0, 1);
        temp_t7 = M2C_FIELD(arg0, void **, 0x134);
        M2C_FIELD(temp_t7, f32 *, 0x150) = 3.4028235e38f;
        M2C_FIELD(temp_t7, f32 *, 0x154) = 3.4028235e38f;
        func_0010B1F0(1);
        break;
    case 1:
        if ((temp_f21 + 6.0f) <= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24)) {
            func_0010B1F0(0);
        }
        if (temp_f20 <= M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 0x134), void **, 0x124), f32 *, 0x24)) {
            temp_f20_2 = func_0010B0D4(0, 6) * 0.03333333f;
            temp_f0 = func_0010B0D4(0, 7);
            temp_t7_2 = M2C_FIELD(arg0, void **, 0x134);
            M2C_FIELD(temp_t7_2, f32 *, 0x150) = temp_f20_2;
            M2C_FIELD(temp_t7_2, f32 *, 0x154) = (f32) ((temp_f0 - 1.0f) * 0.03333333f);
            func_001043E8(arg0, 8, 1);
            M2C_FIELD(arg0, s8 *, 0x2E30) = 0;
            M2C_FIELD(arg0, s8 *, 0x2E31) = 0;
            M2C_FIELD(arg0, s8 *, 0x2E32) = 0;
        }
        break;
    case 2:
        break;
    }
    first = arg0 + 0x870;
    if (func_001651E4(arg0 + 0x940) == 0)
        func_0010CD14(first);
    second = arg0 + 0x950;
    if (func_001651E4(arg0 + 0xA20) == 0)
        func_0010CD14(second);
}
