#include "common.h"
#include "m2c_macros.h"

void func_00354A08(void **arg0, s128 arg1, f32 fparg0) {
    void *temp_t7;

    temp_t7 = *arg0;
    M2C_FIELD(temp_t7, s128 *, 0xC0) = arg1;
    M2C_FIELD(temp_t7, f32 *, 0xD0) = fparg0;
}
