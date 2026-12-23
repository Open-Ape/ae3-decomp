#include "common.h"

extern "C" s32 func_00107118(s32, s32, s32, s32, s32, s32);
extern "C" s32 func_0010CD14__0048303C(s32) __asm__("func_0010CD14");

extern "C" void boss_TomoukiTestRobo_virtual_40(s32 arg0) {
    func_0010CD14__0048303C(func_00107118(0, arg0 + 0xE40, arg0 + 0xEC0, arg0 + 0xF40, arg0 + 0xFC0, 0));
    func_0010CD14__0048303C(arg0 + 0x1740);
}
