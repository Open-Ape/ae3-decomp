#include "common.h"
#include "m2c_macros.h"
void *func_0031AF8C(s32, s32 *, s32, f32);
void func_0031AD78(s32 *, f32);
void func_00350F54(s32 *, s32 *, s32 *);
s32 func_00344DA0();
extern s32 D_0070E788;

void func_0059A590(void *arg0)
{
    s32 sp[0xC];
    s32 tmp[4];
    f32 one = 1.0f;
    void *temp_s1;

    temp_s1 = M2C_FIELD(arg0, void **, 0x20);
    func_0031AD78(tmp, one);
    func_00350F54(sp, &D_0070E788, tmp);
    M2C_FIELD(M2C_FIELD(func_0031AF8C(func_00344DA0(temp_s1), sp, 0, one), void **, 0x140), s32 *, 0x40) = 1;
}
