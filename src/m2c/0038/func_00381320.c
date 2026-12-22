#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00378B88(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */

void func_00381320(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s1;

    temp_s1 = *arg0;
    if (temp_s1 != NULL) {
        temp_s0 = *temp_s1;
        if (temp_s0 != NULL) {
            func_00378B88(temp_s0);
            func_0041A3B0(temp_s0);
        }
        func_0041A3B0(temp_s1);
    }
}
