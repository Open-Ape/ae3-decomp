#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(void *, void *, s32, f32);
s32 func_0033CBF0();
void *func_00344DA0(void *);
s32 func_00350FA8();
s32 *func_0034367C();
extern s32 D_00710AB0;
extern s32 D_00710AC0;

void func_0033E60C(void *arg0)
{
    u8 sp[0x30];
    s32 *var_a1;
    s32 var_t7;

    var_t7 = 1;
    if (!(M2C_FIELD(arg0, f32 *, 0x24C) < -210.0f)) {
        var_t7 = 0;
    }
    if (var_t7 == 0) {
        var_a1 = &D_00710AC0;
    } else {
        var_a1 = &D_00710AB0;
    }
    func_00350FA8(sp, func_0034367C(arg0, var_a1, -1));
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(arg0), sp, 0, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
    func_0033CBF0(arg0, 4);
}
