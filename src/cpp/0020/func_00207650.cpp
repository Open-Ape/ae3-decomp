#include "common.h"

extern "C" void func_004D2DF4(s32, s32, s128, s128, s32, s32, s32, f32);
extern s32 D_006478D0;

extern "C" void func_00207650(s32 arg0, s128 arg1, s128 arg2, s32 arg3, s32 arg4, s32 arg5, f32 fparg0)
{
    func_004D2DF4(D_006478D0, arg0, arg1, arg2, arg3, arg4, arg5, fparg0);
}
