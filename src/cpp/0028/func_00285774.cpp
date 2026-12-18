#include "common.h"

extern "C" s32 func_00244140(s32, s32, s128, s32, s32, f32);
extern s32 D_0064AE00;

extern "C" void func_00285774(s32 arg0, s128 arg1, s32 arg2, s32 arg3, f32 radius) {
    func_00244140(D_0064AE00, arg0 & 0xFF, arg1, arg2, arg3, radius);
}
