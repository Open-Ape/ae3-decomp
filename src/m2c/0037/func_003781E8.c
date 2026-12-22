#include "common.h"
#include "m2c_macros.h"

s32 func_003781E8(s32 arg0, void **arg1) {
    M2C_FIELD(*arg1, void (**)(void), 0x28)();
    return arg0;
}
