#include "common.h"
#include "m2c_macros.h"
void _ZSt20__throw_out_of_rangePKc(const char *);
M2C_UNK func_00376530();
extern s128 D_00718280;
extern const char D_00718290[];

void func_00376340(void **arg0, s32 arg1) {
    /* matching device: align the local storage for quadword accesses. */
    u8 sp[0x40] __attribute__((aligned(16)));
    s32 temp_a0;
    s32 var_s1;
    s32 var_s2;
    u32 temp_t5;
    u32 temp_t7;
    void **temp_t6;
    void *var_s0;

    var_s1 = arg1 >> 8;
    var_s0 = *arg0;
    var_s2 = arg1 & 0xFF;
    if ((u32) var_s1 >= (u32) ((s32) (M2C_FIELD(var_s0, s32 *, 4) - M2C_FIELD(var_s0, s32 *, 0)) >> 2)) {
        _ZSt20__throw_out_of_rangePKc(D_00718290);
    }
    var_s0 = *(void **)(M2C_FIELD(var_s0, u8 **, 0) + (var_s1 << 2));
    temp_t7 = M2C_FIELD(var_s0, u32 *, 0x2C);
    temp_t5 = temp_t7 + 1;
    if (temp_t7 == var_s2) {
        M2C_FIELD(var_s0, u32 *, 0x2C) = temp_t5;
        if (temp_t5 >= (u32) ((s32) (M2C_FIELD(var_s0, s32 *, 0x24) - M2C_FIELD(var_s0, s32 *, 0x20)) >> 5)) {
            temp_t6 = M2C_FIELD(var_s0, void ***, 0x34);
            temp_a0 = M2C_FIELD(*temp_t6, s32 (**)(void **, s128), 8)(temp_t6, D_00718280);
            M2C_FIELD(sp, s128 *, 0x20) = M2C_FIELD(var_s0, s128 *, 0);
            M2C_FIELD(sp, s128 *, 0x30) = M2C_FIELD(var_s0, s128 *, 0x10);
            func_00376530(temp_a0, (sp + 0x20));
        }
    }
}
