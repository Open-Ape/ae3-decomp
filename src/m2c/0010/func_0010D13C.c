#include "common.h"
#include "m2c_macros.h"
void func_0010C940();
void func_0010D4A4();
s32 Octaword_fromText();

void func_0010D13C(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 sp[0x20];
    M2C_FIELD(arg0, s32 *, 0x2C) = arg1;
    Octaword_fromText(sp, arg2);
    M2C_FIELD(arg0, s128 *, 0x40) = (*(s128 *)(sp + 0));
    M2C_FIELD(arg0, s128 *, 0x50) = (*(s128 *)(sp + 16));
    func_0010C940(arg0, arg3);
    func_0010D4A4(arg0, arg4);
}
