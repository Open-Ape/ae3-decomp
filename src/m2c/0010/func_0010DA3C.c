#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_0044E694(M2C_UNK **);                  /* extern */
extern M2C_UNK **D_00630280;

void func_0010DA3C(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00630280;
    if (temp_s0 != NULL) {
        func_0044E694(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00630280 = NULL;
}
