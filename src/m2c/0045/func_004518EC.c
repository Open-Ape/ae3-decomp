#include "common.h"
#include "m2c_macros.h"

void func_004518EC(void *arg0) {
    s32 temp_t6;
    s32 temp_t7;

    temp_t6 = M2C_FIELD(arg0, s32 *, 0x34);
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x38) + 1;
    M2C_FIELD(arg0, s32 *, 0x38) = temp_t7;
    if (temp_t7 >= temp_t6) {
        M2C_FIELD(arg0, s32 *, 0x38) = (s32) (temp_t6 - 1);
    }
}
