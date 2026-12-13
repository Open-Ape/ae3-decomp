#include "common.h"
#include "m2c_macros.h"
void *_Znwj(unsigned);
s32 func_0035AB88();
s32 func_00378100();
void func_003781D0();
f32 func_0037A6E4(void *, f32);
void func_0037A738(void *, f32);
s32 func_005E2CF4();
extern s32 D_006B5518;
extern s32 D_00718F48;

void func_005E2BEC(void *arg0)
{
    u8 sp[0x20];
    s32 **temp_s0_2;
    void *temp_s0;

    temp_s0 = arg0 + 0x40;
    func_0037A738(temp_s0, 1.0f);
    if (M2C_FIELD(arg0, u8 *, 0x44) == 0) {
        if (func_0037A6E4(temp_s0, 1.0f) > 0.1f) {
            if (func_005E2CF4(M2C_FIELD(arg0, void **, 0x14)) != 0) {
                M2C_FIELD(arg0, u8 *, 0x44) = 1U;
            }
        }
    } else {
        func_0037A738(arg0 + 0x48, 1.0f);
        if (M2C_FIELD(arg0, f32 *, 0x48) > 0.1f) {
            temp_s0_2 = _Znwj(0x40);
            func_0035AB88(sp, &D_00718F48);
            func_00378100(temp_s0_2, sp);
            *temp_s0_2 = &D_006B5518;
            func_003781D0(arg0, temp_s0_2);
        }
    }
}
