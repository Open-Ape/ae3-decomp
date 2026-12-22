#include "common.h"
#include "m2c_macros.h"

s32 func_003B3C38(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x70A8) = arg1;
    M2C_FIELD(arg0, s32 *, 0x70AC) = arg2;
    return 0;
}
