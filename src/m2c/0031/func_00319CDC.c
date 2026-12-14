#include "common.h"
#include "m2c_macros.h"
s32 *func_0028A31C(void);
s32 func_0028A3D0();
void func_0028A464();
s32 func_0031A9D8(s32, s32);
void func_0031A9EC(void *, s32, s32);
s32 func_0036EDAC();
int snprintf(char *, u32, const char *, ...);
extern s32 D_007090D0;
extern s32 D_00709108;
extern char D_00709118;

s32 func_00319CDC(s32 arg0, s32 arg1, u8 arg2, s32 *arg3) {
    u8 sp[0x20];
    void *temp_v0;
    s32 *temp_v0_2;
    s32 temp_v0_3;
    s32 var_t7;

    temp_v0 = (void *)func_0036EDAC(func_0031A9D8(arg0, arg1), &D_00709108, &D_007090D0);
    func_0031A9EC(temp_v0, arg0, arg1);
    snprintf(sp, 0x20, &D_00709118, temp_v0);
    temp_v0_2 = func_0028A31C();
    temp_v0_3 = func_0028A3D0(temp_v0_2, sp, temp_v0, 0);
    *arg3 = temp_v0_3;
    var_t7 = 0;
    if (temp_v0_3 >= 0) {
        func_0028A464(temp_v0_2, temp_v0_3, arg2);
        var_t7 = (s32)temp_v0;
    }
    return var_t7;
}
