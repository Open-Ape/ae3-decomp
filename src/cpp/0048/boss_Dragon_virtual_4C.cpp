#include "common.h"
#include "placeholder.h"

extern "C" u8 *func_00107118__004899C4(s32, s32, s32, s32, s32, s32) __asm__("func_00107118");
extern "C" s32 func_0010CD14__004899C4(void *) __asm__("func_0010CD14");

extern "C" void boss_Dragon_virtual_4C(s32 arg0) {
    u8 *temp_2;

    temp_2 = func_00107118__004899C4(0, arg0 + 0x1840, arg0 + 0x18C0, 0, 0, 0);
    FIELD(temp_2, s8, 0x7B) = 1;
    func_0010CD14__004899C4(temp_2);
}
