#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002440EC(M2C_UNK **);                  /* extern */
M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00691FD4;

void func_00290680(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00691FD4;
    if (temp_s0 != NULL) {
        func_002440EC(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00691FD4 = NULL;
}
