#include "common.h"
#include "m2c_macros.h"

void *func_0023C1B0(void *arg0, void *arg1, s32 arg2) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(arg1, s32 *, 0xD0) + (arg2 * 0x30);
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x10);
    return arg0;
}
