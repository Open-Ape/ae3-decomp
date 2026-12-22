#include "common.h"
#include "m2c_macros.h"

void func_005B2FB4(void *arg0) {
    s128 temp_t7;

    temp_t7 = 0;
    M2C_FIELD(arg0, s32 *, 0) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
    M2C_FIELD(arg0, s32 *, 8) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x20) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x30) = temp_t7;
}
