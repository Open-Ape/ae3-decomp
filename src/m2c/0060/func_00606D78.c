#include "common.h"
void *_Znwj(u32);
#include "m2c_macros.h"
s32 func_0035AB88();
s32 func_00378100();
void func_003781D0();
f32 func_0037A6E4();
extern s32 D_006B6578;
extern s32 D_0071B168;

void func_00606D78(void *arg0)
{
    u8 sp[0x20];
    s32 **temp_s0;

    if (func_0037A6E4(M2C_FIELD(arg0, s32 *, 0x14) + 0x184) > 0.2f) {
        temp_s0 = _Znwj(0x40);
        func_0035AB88(sp, &D_0071B168);
        func_00378100(temp_s0, sp);
        *temp_s0 = &D_006B6578;
        func_003781D0(arg0, temp_s0);
    }
}
