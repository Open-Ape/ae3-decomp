#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_00699A00;

void func_00384578(void) {
    M2C_UNK *temp_s0;

    temp_s0 = D_00699A00;
    if (temp_s0 != NULL) {
        func_00384514(temp_s0);
        func_0041A3B0(temp_s0);
    }
    D_00699A00 = NULL;
}
