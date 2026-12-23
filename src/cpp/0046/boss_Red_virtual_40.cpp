#include "common.h"
#include "placeholder.h"

extern "C" s32 func_00107118(s32, s32, s32, s32, s32, s32);
extern "C" s32 func_0010CD14__0046E520(s32) __asm__("func_0010CD14");

extern "C" void boss_Red_virtual_40(u8 *arg0) {
    s32 temp_14;
    s32 temp_6;

    temp_14 = FIELD(arg0, s32, 0x58);
    if (temp_14 != 1) {
        if (temp_14 != 2) {
            temp_6 = FIELD(arg0, s32, 0x5F0);
            func_0010CD14__0046E520(func_00107118(0, temp_6 + 0x1D30, temp_6 + 0x1DB0, temp_6 + 0x1E30, 0, 0));
        }
    }
}
