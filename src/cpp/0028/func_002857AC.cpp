#include "common.h"

extern "C" void func_00244348(s32, s32, s128, s128, f32, s32, s32);
extern s32 D_0064AE00;

extern "C" void func_002857AC(s32 arg0, s128 arg1, f32 radius, s128 arg2, s32 arg3, s32 arg4) {
    func_00244348(D_0064AE00, arg0 & 0xFF, arg1, arg2, radius, arg3, arg4);
}
