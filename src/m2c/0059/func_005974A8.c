#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54();
extern M2C_UNK D_0070E200;

void func_005974A8(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *var_s0;
    f32 var_f12;
    f32 var_f13;
    void *var_s1;
    void *var_s2;

    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(var_s1, s32 *, 0x840) = 0x22;
    var_s2 = arg0;
    if (M2C_FIELD(var_s1, f32 *, 0x24C) > 0.4f) {
        var_f12 = 0.7f;
        var_f13 = 4.0f;
    } else {
        var_f13 = 1.0f;
        var_f12 = 1.0f;
    }
    var_s0 = (sp + 0x30);
    func_0031ADC4(var_s0, var_f12, var_f13);
    func_00350F54(sp, &D_0070E200, var_s0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s1), sp, 2, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    M2C_FIELD(var_s2, f32 *, 0x168) = 8.0f;
}
