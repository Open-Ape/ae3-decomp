#include "common.h"
#include "m2c_macros.h"
f32 func_0036F4D4();
extern s32 D_00698E48;

void func_00544A1C(void *arg0, s128 arg1, s128 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0)
{
    s32 var_t6;

    var_t6 = 1;
    do {
        var_t6 -= 1;
    } while (var_t6 != -1);
    M2C_FIELD(arg0, s128 *, 0) = arg1;
    M2C_FIELD(arg0, s128 *, 0x10) = arg2;
    M2C_FIELD(arg0, s32 *, 0x30) = arg3;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32)arg4;
    M2C_FIELD(arg0, f32 *, 0x38) = fparg0;
    M2C_FIELD(arg0, s32 *, 0x3C) = (s32)arg5;
    M2C_FIELD(arg0, f32 *, 0x20) = func_0036F4D4(&D_00698E48);
    M2C_FIELD(arg0, f32 *, 0x24) = func_0036F4D4(&D_00698E48);
    M2C_FIELD(arg0, f32 *, 0x28) = func_0036F4D4(&D_00698E48);
    M2C_FIELD(arg0, f32 *, 0x2C) = func_0036F4D4(&D_00698E48);
}
