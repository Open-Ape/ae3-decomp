#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0024BBE4(M2C_UNK *);                   /* extern */
M2C_UNK func_0024BFF8(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */

void func_00279CB8(M2C_UNK *arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        func_0024BFF8(temp_t7);
        temp_s0 = *arg0;
        if (temp_s0 != NULL) {
            func_0024BBE4(temp_s0);
            func_0041A3B0(temp_s0);
        }
        *arg0 = NULL;
    }
}
