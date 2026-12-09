#include "common.h"
#include "placeholder.h"

extern "C" s32 func_001F0768__001F1174(s32, s32, s32, s32, s32) __asm__("func_001F0768");
extern "C" void func_001F1124(u8 *arg0);
extern "C" s32 func_003704E8(s32);

extern "C" void func_001F1174(u8 *arg0) {
    func_001F0768__001F1174(func_003704E8(FIELD(arg0, s32, 0x2C)), FIELD(arg0, s32, 0x18) + 2, FIELD(arg0, s32, 0x1C) + 2, FIELD(arg0, s32, 0x20) - 4, 0x12);
    func_001F1124(arg0);
}
