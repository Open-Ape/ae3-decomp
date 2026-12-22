#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */

void func_0027F0BC(void *arg0) {
    M2C_UNK *temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 0x4C);
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
        M2C_FIELD(arg0, M2C_UNK **, 0x4C) = NULL;
    }
}
