#include "common.h"
#include "m2c_macros.h"

void *EntityState_onGetNestedStateName(void *arg0) {
    s128 temp_t7;

    temp_t7 = 0;
    M2C_FIELD(arg0, s128 *, 0) = temp_t7;
    M2C_FIELD(arg0, s128 *, 0x10) = temp_t7;
    return arg0;
}
