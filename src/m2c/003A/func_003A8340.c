#include "common.h"
#include "m2c_macros.h"

s32 func_003A8340(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = M2C_FIELD(arg0, u8 *, 0x12) ^ 1;
    M2C_FIELD(arg0, u8 *, 0x12) = (u8) ((arg1 & 0xFF) != 0);
    return temp_v0 == 0;
}
