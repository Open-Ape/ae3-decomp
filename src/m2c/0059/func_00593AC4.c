#include "common.h"
#include "m2c_macros.h"

void func_0031AE0C(f32 *, f32, f32, f32);
void *func_0031AF8C(void *, void *, s32, f32);
void *func_00344DA0(void *);
s32 func_00350F54(s32, s32, void *);
extern M2C_UNK D_0070D200;

void func_00593AC4(void *arg0) {
    u8 sp[0x40] __attribute__((aligned(16)));
    f32 *var_s0;
    void *var_s1;
    void *var_s2;

    var_s0 = (f32 *)(sp + 0x30);
    var_s1 = arg0;
    var_s2 = M2C_FIELD(arg0, void **, 0x20);
    func_0031AE0C(var_s0, 1.5f, 6.0f, 22.0f);
    func_00350F54((s32)sp, (s32)&D_0070D200, var_s0);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(var_s2), sp, 3, 1.0f), void **, 0x140), s32 *, 0x40) = 3;
    M2C_FIELD(var_s1, s32 *, 0x184) = 4;
    M2C_FIELD(var_s1, f32 *, 0x170) = 8.0f;
    M2C_FIELD(var_s1, f32 *, 0x174) = 16.1f;
}
