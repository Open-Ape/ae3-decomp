#include "common.h"
#include "m2c_macros.h"

void func_0036F12C(void *arg0, M2C_UNK *arg1) {
    M2C_UNK *temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0xC);
    M2C_FIELD(arg0, M2C_UNK **, 0xC) = arg1;
    *arg1 = temp_t7;
}
