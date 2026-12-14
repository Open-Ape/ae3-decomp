#include "common.h"
#include "m2c_macros.h"
s32 func_00185B5C();
void func_00441F40();

s128 func_001825E8(s32 arg0) {
    u8 sp[0x40];
    func_00441F40(sp);
    func_00185B5C(arg0 + 0x10, sp);
    return (*(s128 *)(sp + 48));
}
