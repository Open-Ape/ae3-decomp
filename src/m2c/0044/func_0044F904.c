#include "common.h"
#include "m2c_macros.h"

void func_0044F904(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x34) + 1;
    M2C_FIELD(arg0, s32 *, 0x34) = temp_t7;
    if (temp_t7 >= 0x33) {
        M2C_FIELD(arg0, s32 *, 0x34) = 0x32;
    }
}
