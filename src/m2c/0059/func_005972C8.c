#include "common.h"
#include "m2c_macros.h"

void func_0031ADC4(void *, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
void func_003466E4();
int func_00350970();
s32 func_00350F54();
extern void *D_006971D8;
extern M2C_UNK D_0070E1D8;

void func_005972C8(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    void *var_s0;
    f32 var_f20;
    void *var_s1;

    var_s0 = (sp + 0x30);
    var_f20 = 1.0f;
    var_s1 = M2C_FIELD(arg0, void **, 0x20);
    M2C_FIELD(D_006971D8, f32 *, 0xDC) = 0.3f;
    M2C_FIELD(D_006971D8, f32 *, 0xE0) = 0.4f;
    func_0031ADC4(var_s0, 1.0f, 4.0f);
    func_00350F54(sp, &D_0070E1D8, var_s0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s1), sp, 3, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    if (func_00350970() == 0) {
        func_003466E4(var_s1, 0, 1);
    }
}
