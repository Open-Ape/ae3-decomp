#include "common.h"

extern "C" s32 func_00107118__00491304(...) __asm__("func_00107118");
extern "C" s32 func_0010CD14__00491304(...) __asm__("func_0010CD14");

extern "C" void boss_Yellow_virtual_68(u8 *arg0) {
    if ((*(s32*)((u8*)(arg0) + (0x58))) != 0xC) {
        func_0010CD14__00491304(func_00107118__00491304(0, arg0 + 0x19F0, arg0 + 0x1A70, arg0 + 0x1AF0, 0, 0));
    }
}
