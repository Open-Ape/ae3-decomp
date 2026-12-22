#include "common.h"
#include "m2c_macros.h"

void func_001ED134(void *arg0, s64 arg1) {
    M2C_FIELD(arg0, s64 *, 0) = arg1;
    M2C_FIELD(arg0, s8 *, 8) = 1;
}
