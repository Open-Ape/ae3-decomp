#include "common.h"

extern "C" s32 func_00244224(s32, s32, s128, s32, s128, s32, s32);
extern s32 D_0064AE00;

extern "C" void func_0028572C(s32 arg0, s128 arg1, s32 arg2, s128 arg3, s32 arg4, s32 arg5) {
    func_00244224(D_0064AE00, arg0 & 0xFF, arg1, arg2, arg3, arg4, arg5);
}
