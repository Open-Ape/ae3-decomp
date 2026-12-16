#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54();
s32 func_0036F508();
extern f32 D_00635484;
extern M2C_UNK D_00698E48;
extern M2C_UNK D_0070C458;

void func_00590DD0(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *var_s0;
    void *var_s1;
    void *var_s2;

    var_s0 = (sp + 0x30);
    var_s2 = arg0;
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    func_0031ADC4(var_s0, 0.05f, 43.0f);
    func_00350F54(sp, &D_0070C458, var_s0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s1), sp, 3, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    M2C_FIELD(var_s2, s32 *, 0x1A4) = (s32) (((f32) func_0036F508(&D_00698E48, 2, 5) + 0.499999f) * D_00635484 * 0.016666666f);
}
