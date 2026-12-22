#include "common.h"
#include "m2c_macros.h"

s32 func_00558604(void *arg0, s32 arg1, s32 arg2) {
    return (M2C_FIELD(arg0, u8 *, 0x74) != 0) ? 0 : arg2;
}
