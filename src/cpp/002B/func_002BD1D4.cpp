#include "common.h"
#include "placeholder.h"

extern "C" u8 *func_002BD32C(s32);

extern "C" void func_002BD1D4(s32 arg0, s128 arg1) {
    FIELD(func_002BD32C(arg0), s128, 0x20) = arg1;
}
