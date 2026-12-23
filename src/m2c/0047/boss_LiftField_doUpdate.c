#include "common.h"
#include "m2c_macros.h"

void func_001043E8(void *, s32, u8);
void func_004772DC(void *);
void func_004773B8(void *);
void func_004774FC(void *);

void boss_LiftField_doUpdate(void *arg0) {
    s32 var_a1;
    u32 temp_t6;
    void *var_a0;
    void *var_a0_2;
    void *var_a0_3;
    void *var_a0_4;

    temp_t6 = M2C_FIELD(arg0, u32 *, 0x58);
    switch (temp_t6) {
    case 0:
        return;
    case 1:
        func_001043E8(M2C_FIELD(arg0, void **, 0x124), 2, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x128), 2, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x12C), 2, 1);
        var_a0 = M2C_FIELD(arg0, void **, 0x130);
block_3:
        func_001043E8(var_a0, 2, 1);
        var_a0_2 = arg0;
        var_a1 = 7;
        func_001043E8(var_a0_2, var_a1, 1);
        return;
    case 2:
        var_a0_3 = M2C_FIELD(arg0, void **, 0x134);
block_8:
        func_001043E8(var_a0_3, 2, 1);
        var_a0_4 = M2C_FIELD(arg0, void **, 0x138);
block_9:
        func_001043E8(var_a0_4, 2, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x13C), 2, 1);
        var_a0 = M2C_FIELD(arg0, void **, 0x140);
        goto block_3;
    case 3:
        func_001043E8(M2C_FIELD(arg0, void **, 0x124), 2, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x128), 2, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x134), 2, 1);
        var_a0 = M2C_FIELD(arg0, void **, 0x138);
        goto block_3;
    case 4:
        func_001043E8(M2C_FIELD(arg0, void **, 0x12C), 2, 1);
        var_a0_4 = M2C_FIELD(arg0, void **, 0x130);
        goto block_9;
    case 5:
        func_004772DC(arg0);
        return;
    case 6:
        func_001043E8(M2C_FIELD(arg0, void **, 0x128), 2, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x12C), 2, 1);
        var_a0_3 = M2C_FIELD(arg0, void **, 0x130);
        goto block_8;
    case 7:
        func_004773B8(arg0);
        return;
    case 8:
        func_001043E8(M2C_FIELD(arg0, void **, 0x124), 3, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x128), 3, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x12C), 3, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x130), 3, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x134), 3, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x138), 3, 1);
        func_001043E8(M2C_FIELD(arg0, void **, 0x13C), 3, 1);
        var_a0_2 = M2C_FIELD(arg0, void **, 0x140);
        var_a1 = 3;
        func_001043E8(var_a0_2, var_a1, 1);
        return;
    case 9:
        func_004774FC(arg0);
        return;
    }
}
