#include "common.h"

extern s32 D_006981D0;
extern s32 D_007151B8;
extern "C" s32 func_00362B08(...);
extern "C" s32 func_00368C30__0036A2D8(s32) __asm__("func_00368C30");
extern "C" s32 func_0036A098__0036A2D8(s32, s32, s32, void *, void *, s32) __asm__("func_0036A098");
extern s32 D_007151C8;

extern "C" s32 func_0036A2D8(s32 arg0, s32 arg1) {
    s32 var_16;

    var_16 = arg1;
    if (arg1 == 0) {
        var_16 = func_00362B08();
    }
    return func_0036A098__0036A2D8(arg0, var_16, func_00368C30__0036A2D8(D_006981D0), &D_007151B8, &D_007151C8, 0);
}
