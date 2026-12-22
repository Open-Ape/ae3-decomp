#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254FF0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */

void func_004F0738(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;
    M2C_UNK **temp_s0_2;

    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0);
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK ***, 4);
    if (temp_s0_2 != NULL) {
        func_00254FF0(temp_s0_2);
        func_0041A3B0(temp_s0_2);
    }
}
