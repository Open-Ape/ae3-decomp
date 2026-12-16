#include "common.h"
#include "m2c_macros.h"

void *func_003278CC();
void * func_00327B38();
void * func_0033E930(void *, M2C_UNK, f32, f32);
s32 func_003439A0();
void func_00343FB8();
u128 func_0047DACC(s128, f32);
void func_00588E54();

void *func_00586B24(void *arg0) {
    s32 temp_t7;
    s32 var_t7;
    void *var_v0;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_s1;
    void *temp_s1_2;
    void *temp_t6;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(temp_s1, s128 *, 0xD0) = func_0047DACC(0, 3.0f);
    func_00588E54(M2C_FIELD(arg0, void **, 0x2C));
    if (M2C_FIELD(arg0, u8 *, 0x2A) != 0) {
        if (func_003439A0(temp_s1, 4) != 0) {
            temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
            M2C_FIELD(arg0, _Bool *, 0x52) = 1;
            func_00327B38(temp_a0, M2C_FIELD(temp_a0, s128 *, 0xB0), 1);
        }
    }
    func_00343FB8(temp_s1);
    temp_t6 = M2C_FIELD(arg0, void **, 0x2C);
    var_t7 = 0;
    if (M2C_FIELD(temp_t6, f32 *, 0xD0) <= 0.0f) {
        var_t7 = M2C_FIELD(temp_t6, s32 *, 0xD4) > 0;
    }
    if (var_t7 & 0xFF) {
        if (func_003439A0(temp_s1, 3) != 0) {
            var_v0 = func_003278CC(M2C_FIELD(arg0, void **, 0x2C), 1);
        } else {
            goto block_9;
        }
    } else {
block_9:
        temp_t7 = M2C_FIELD(arg0, s32 *, 0x4C) - 1;
        M2C_FIELD(arg0, s32 *, 0x4C) = temp_t7;
        if (temp_t7 == 0) {
            var_v0 = func_0033E930(temp_s1, 1, 1.0f, M2C_FIELD(temp_s1, f32 *, 0x24C));
        } else {
            temp_s1_2 = M2C_FIELD(arg0, void **, 0x20);
            M2C_FIELD(temp_s1_2, s128 *, 0xD0) = func_0047DACC(0, 3.0f);
            func_00588E54(M2C_FIELD(arg0, void **, 0x2C));
            if (M2C_FIELD(arg0, u8 *, 0x2A) != 0) {
                if (func_003439A0(temp_s1_2, 4) != 0) {
                    temp_a0_2 = M2C_FIELD(arg0, void **, 0x2C);
                    M2C_FIELD(arg0, _Bool *, 0x52) = 1;
                    var_v0 = func_00327B38(temp_a0_2, M2C_FIELD(temp_a0_2, s128 *, 0xB0), 1);
                } else {
                    goto block_14;
                }
            } else {
block_14:
                var_v0 = 0;
            }
        }
    }
    return var_v0;
}
