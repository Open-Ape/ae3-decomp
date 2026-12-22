#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_004E3EF8(M2C_UNK **);                  /* extern */

void func_0021F690(void *arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 4);
    if (temp_s0 != NULL) {
        func_004E3EF8(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
