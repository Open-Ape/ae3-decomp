#include "common.h"

extern "C" s32 func_00107118(s32, s32, s32, s32, s32, s32);
extern "C" s32 func_0010CD14__004892B8(s32) __asm__("func_0010CD14");

extern "C" void boss_Dragon_virtual_44(s32 arg0) {
    func_0010CD14__004892B8(func_00107118(0, arg0 + 0xFC0, arg0 + 0x1040, 0, 0, 0));
}
