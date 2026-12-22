#include "common.h"
#include "m2c_macros.h"

s32 func_003B3C48(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x1C) = arg1;
    M2C_FIELD(arg0, s32 *, 0x20) = arg2;
    return 0;
}
