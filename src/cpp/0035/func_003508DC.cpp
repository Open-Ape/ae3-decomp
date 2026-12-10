#include "common.h"

extern s32 D_00697CF0;
extern "C" s32 func_0033EF2C(s32, s32, s128, s128);
extern "C" s32 func_00346D44(s32);
extern "C" s32 func_00350968__003508DC(s32) __asm__("func_00350968");
extern "C" s32 func_0035097C__003508DC(s32) __asm__("func_0035097C");
extern "C" s32 _Znwj(s32);

extern "C" s32 func_003508DC(s32 arg0, s32 arg1, s32 arg2, s128 arg3, s128 arg4) {
    s32 temp_2;

    D_00697CF0 = arg0;
    func_00350968__003508DC(arg1);
    func_0035097C__003508DC(arg2);
    temp_2 = _Znwj(0x50);
    func_0033EF2C(temp_2, arg0 + 0x10, arg3, arg4);
    func_00346D44(temp_2);
    return temp_2;
}
