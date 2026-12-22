#include "common.h"
#include "m2c_macros.h"

void func_003695E4(void **arg0) {
    void *temp_t6;

    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s32 *, 0x2C) = 0;
    M2C_FIELD(temp_t6, s32 *, 0x20) = (s32) (M2C_FIELD(temp_t6, s32 *, 0x20) + 1);
}
