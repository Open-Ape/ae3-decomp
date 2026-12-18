#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_00104470(void *, s32);
void func_0010CD14(void *);

void func_0046A8A8(void *arg0) {
    s32 mode;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_a0_3;
    void *temp_t7;

    mode = -1;
    if ((M2C_FIELD(arg0, u8 *, 0x78) == 0) && !(M2C_FIELD(arg0, f32 *, 0x6C) > 0.0f)) {
        mode = M2C_FIELD(arg0, s32 *, 0x60);
    }
    switch (mode) {
    case -1: break;
    case 0:
        func_00104470(arg0, 1);
        M2C_FIELD(arg0, f32 *, 0x6C) = 5.0f;
        break;
    case 1:
        temp_t7 = M2C_FIELD(arg0, void **, 0x124);
        {
            f32 value = 0.0f;
            M2C_FIELD(temp_t7, f32 *, 0x70) = value;
        }
        func_001043E8(temp_t7, 2, 1);
        temp_a0 = M2C_FIELD(arg0, void **, 0x128);
        M2C_FIELD(temp_a0, f32 *, 0x70) = 0.0f;
        func_001043E8(temp_a0, 2, 1);
        temp_a0_2 = M2C_FIELD(arg0, void **, 0x12C);
        M2C_FIELD(temp_a0_2, f32 *, 0x70) = 0.0f;
        func_001043E8(temp_a0_2, 2, 1);
        temp_a0_3 = M2C_FIELD(arg0, void **, 0x130);
        M2C_FIELD(temp_a0_3, f32 *, 0x70) = 0.0f;
        func_001043E8(temp_a0_3, 2, 1);
        func_00104470(arg0, 1);
        func_0010CD14(arg0 + 0x150);
        break;
    }
}
