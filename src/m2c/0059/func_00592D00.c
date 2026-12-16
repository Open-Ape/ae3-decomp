#include "common.h"
#include "m2c_macros.h"

void func_0031AE0C(f32 *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54(s32, s32, void *);
extern f32 D_00635484;
extern M2C_UNK D_0070CBD0;

void func_00592D00(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 *var_s1;
    f32 var_f20;
    void *temp_t5;
    void *var_s0;
    void *var_s2;

    var_s0 = arg0;
    var_s1 = (f32 *)(sp + 0x30);
    var_s2 = M2C_FIELD(var_s0, void **, 0x20);
    var_f20 = 1.0f;
    M2C_FIELD(var_s0, s32 *, 0x16C) = (s32) (D_00635484 * 8.499998f * 0.016666666f);
    func_0031AE0C(var_s1, 1.0f, 6.0f, 34.0f);
    func_00350F54((s32)sp, (s32)&D_0070CBD0, var_s1);
    temp_t5 = M2C_FIELD(func_0031AF8C(func_00344DA0(var_s2), sp, 3, 1.0f), void **, 0x140);
    M2C_FIELD(temp_t5, s32 *, 0x40) = 1;
    M2C_FIELD(M2C_FIELD(var_s0, void **, 0x168), _Bool *, 0x84) = 1;
}
