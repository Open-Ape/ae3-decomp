#include "common.h"
#include "m2c_macros.h"

void func_0033FA50(void *arg0, s128 arg1) {
    void *temp_t6;

    temp_t6 = M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x40);
    M2C_FIELD(temp_t6, s128 *, 0x900) = arg1;
    M2C_FIELD(temp_t6, s8 *, 0x910) = 1;
}
