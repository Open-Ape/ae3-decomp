#include "common.h"
#include "m2c_macros.h"

s32 func_001F7B28();
M2C_UNK func_001F7BEC(s32, s32);

void func_001F7CCC(s32 arg0, s32 arg1) {
    func_001F7BEC(arg0, func_001F7B28(arg0) + arg1);
}
