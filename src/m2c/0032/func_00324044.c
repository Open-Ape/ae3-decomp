#include "common.h"
#include "m2c_macros.h"
f32 func_0026FAA0(s32 *, f32);
s32 func_0029157C();
void func_00291708(void *, u8, f32);
s32 func_00323FD4();
void func_003482C0(s32, s32, s32, s32 *, f32);
s32 func_00348560();
void func_00349B2C();
extern s32 D_00649910;
extern s32 D_00709B18;
extern s32 D_00709B30;

void func_00324044(void *arg0, f32 fparg0)
{
    f32 temp_f20;
    s32 temp_s0;
    s32 temp_s1;

    temp_s1 = func_00323FD4();
    temp_f20 = func_0026FAA0(&D_00649910, fparg0);
    func_00291708((void *)func_0029157C(), 0, temp_f20);
    if (func_00323FD4(arg0) == 0) {
        return;
    }
    if (temp_s1 != 0) {
        return;
    }
    temp_s0 = M2C_FIELD(arg0, s32 *, 4) + 0x3D0;
    func_003482C0(temp_s0, 0, 7, &D_00709B18, 1.0f);
    func_00349B2C(temp_s0, &D_00709B30);
    func_00348560(temp_s0);
}
