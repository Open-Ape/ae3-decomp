#include "common.h"
#include "m2c_macros.h"

void *func_00105A38(void *arg0, s32 arg1, s32 arg2) {
    void *temp_a2;

    temp_a2 = (arg2 << 5) + arg1;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_a2, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_a2, s128 *, 0x10);
    return arg0;
}
