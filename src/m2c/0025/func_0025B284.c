#include "common.h"
#include "m2c_macros.h"

void func_0025B284(void *arg0, s32 arg1) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x40);
    M2C_FIELD(((((temp_t7 * 8) + M2C_FIELD(((temp_t7 * 4) + arg0), s32 *, 0x44)) * 4) + arg0), s32 *, 0x64) = arg1;
}
