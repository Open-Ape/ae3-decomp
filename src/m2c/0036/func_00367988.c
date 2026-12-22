#include "common.h"
#include "m2c_macros.h"

void *func_00367988(void *arg0, void **arg1) {
    void *temp_t6;

    temp_t6 = *arg1;
    M2C_FIELD(arg0, s128 *, 0) = (s128) M2C_FIELD(temp_t6, s128 *, 0x40);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(temp_t6, s128 *, 0x50);
    return arg0;
}
