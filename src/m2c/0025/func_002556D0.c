#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00254FF0(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00649440;

void func_002556D0(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00649440;
    if (temp_s0 != NULL) {
        func_00254FF0(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00649440 = NULL;
}
