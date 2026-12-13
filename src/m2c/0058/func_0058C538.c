#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(s32, void *, s32, f32);
s32 func_00344DA0();
s32 func_00350FA8();
extern s32 D_0070BA18;

void func_0058C538(void *arg0)
{
    u8 sp[0x30];
    s32 temp_s0;

    temp_s0 = M2C_FIELD(arg0, s32 *, 0x20);
    func_00350FA8(sp, &D_0070BA18);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s0), sp, 4, 1.0f), void **, 0x140), s32 *, 0x40) = 1;
}
