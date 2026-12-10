#include "common.h"

extern s32 D_00697F3C;
extern s32 D_007151C8;
extern s32 D_007151D0;
extern s32 D_007151E0;
extern "C" s32 func_003634D8(...);
extern "C" s32 func_0036A098(s32, s32 *, s32, s32 *, s32 *, s32);

extern "C" void func_0036A5CC(s32 arg0) {
    func_003634D8();
    func_0036A098(arg0, &D_007151D0, D_00697F3C, &D_007151E0, &D_007151C8, 5);
}
