#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
void func_0028F394(M2C_UNK **arg0);                 /* static */
extern M2C_UNK **D_00691FC8;

void func_0028F308(void) {
    M2C_UNK **temp_s0;

    temp_s0 = D_00691FC8;
    if (temp_s0 != NULL) {
        func_0028F394(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00691FC8 = NULL;
}
