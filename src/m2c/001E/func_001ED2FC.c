#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
extern M2C_UNK *D_0063F970;

void func_001ED2FC(void) {
    M2C_UNK *temp_s0;

    temp_s0 = D_0063F970;
    if (temp_s0 != NULL) {
        func_001ED284(temp_s0);
        func_0041A3B0(temp_s0);
        D_0063F970 = NULL;
    }
}
