#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0020B3F4(void *, M2C_UNK);                /* extern */

void func_00316848(void **arg0, s128 arg1) {
    void *temp_t6;

    func_0020B3F4(*arg0 + 0x14, 0);
    temp_t6 = *arg0;
    M2C_FIELD(temp_t6, s128 *, 0x20) = arg1;
    M2C_FIELD(temp_t6, s8 *, 0x31) = 1;
}
