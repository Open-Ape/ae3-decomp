#include "common.h"
#include "m2c_macros.h"

void func_002586B8(void *arg0, s128 arg1, s128 arg2) {
    M2C_FIELD(arg0, s128 *, 0x140) = arg1;
    M2C_FIELD(arg0, s128 *, 0x150) = arg2;
}
