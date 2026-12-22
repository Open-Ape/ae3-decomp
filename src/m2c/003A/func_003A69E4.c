#include "common.h"
#include "m2c_macros.h"

void func_003A69E4(void *arg0, s128 arg1) {
    M2C_FIELD(arg0, s128 *, 0x10) = arg1;
    M2C_FIELD(arg0, s8 *, 4) = 1;
}
