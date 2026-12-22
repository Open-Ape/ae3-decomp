#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_005B53C8(M2C_UNK **);                  /* extern */

void func_0035AEDC(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        func_005B53C8(temp_s0);
        func_0041A3B0(temp_s0);
    }
}
