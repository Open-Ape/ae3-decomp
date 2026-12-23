#include "common.h"
#include "placeholder.h"

extern "C" s32 func_00107118(s32, s32, s32, s32, s32, s32);
extern "C" s32 func_0010CD14__0046E628(s32) __asm__("func_0010CD14");

extern "C" void boss_Red_virtual_48(u8 *arg0) {
    s32 temp_8;

    temp_8 = FIELD(arg0, s32, 0x5F0);
    func_0010CD14__0046E628(func_00107118(0, temp_8 + 0x1830, temp_8 + 0x18B0, temp_8 + 0x1930, temp_8 + 0x19B0, temp_8 + 0x1A30));
}
