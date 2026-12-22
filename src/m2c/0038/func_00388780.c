#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00388424(M2C_UNK *);                   /* extern */
M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */

void func_00388780(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_t7;

    temp_t7 = *arg0;
    if (temp_t7 != NULL) {
        func_00388424(temp_t7);
        temp_s0 = *arg0;
        if (M2C_FIELD(temp_s0, u8 *, 0xA1) != 0) {
            if (temp_s0 != NULL) {
                func_003883D4(temp_s0);
                func_0041A3B0(temp_s0);
            }
            *arg0 = NULL;
        }
    }
}
