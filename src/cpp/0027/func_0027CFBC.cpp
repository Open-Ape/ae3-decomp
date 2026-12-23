#include "common.h"
#include "placeholder.h"

extern "C" u8 *func_0027CCFC(s32, s32);

extern "C" void func_0027CFBC(s32 arg0, s32 arg1, s128 arg2) {
    FIELD(func_0027CCFC(arg0, arg1), s128, 0x30) = arg2;
}
