#include "common.h"
#include "placeholder.h"

extern "C" void _ZdlPv__0018887C(void *) __asm__("_ZdlPv");
extern "C" s32 func_00275C90__0018887C(void *) __asm__("func_00275C90");
extern "C" u8 *func_00275FF8(void *);
extern "C" s32 func_00315A0C(void *, s128, s128, s32, s32, s32, s32);

extern "C" void func_0018887C(u8 *arg0) {
    s128 temp_16;
    u8 *temp_15;
    u8 *temp_16_2;

    temp_15 = FIELD(arg0, u8 *, 8);
    if (temp_15 != 0) {
        temp_16 = FIELD(temp_15, s128, 0x50);
        func_00315A0C(arg0 + 0x2d0, FIELD(func_00275FF8(temp_15), s128, 0x30), temp_16, 0, 0, 0, 0);
        temp_16_2 = FIELD(arg0, u8 *, 8);
        if (temp_16_2 != 0) {
            func_00275C90__0018887C(temp_16_2);
            _ZdlPv__0018887C(temp_16_2);
        }
        FIELD(arg0, u8 *, 8) = 0;
    }
}
