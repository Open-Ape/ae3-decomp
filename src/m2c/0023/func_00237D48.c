#include "common.h"
#include "m2c_macros.h"

void func_00237D48(void *arg0) {
    s128 temp_t7;

    temp_t7 = M2C_ERROR(/* unknown instruction: por $t7, $zero, $zero */);
    M2C_FIELD(arg0, s32 *, 0x20) = 0;
    M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0) = temp_t7;
}
