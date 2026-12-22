#include "common.h"
#include "m2c_macros.h"

void func_0044F8EC(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x34) - 1;
    M2C_FIELD(arg0, s32 *, 0x34) = (s32) ((temp_t7 < 0) ? 0 : temp_t7);
}
