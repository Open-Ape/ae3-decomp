#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0038C18C();                   /* extern */
M2C_UNK func_0041A3B0();                   /* extern */
void func_0038D4FC();                  /* static */

void func_0038CA9C(void *arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s0_2;
    M2C_UNK *temp_t7;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_t7 != NULL) {
        func_0038D4FC(temp_t7);
        temp_s0 = M2C_FIELD(arg0, M2C_UNK **, 4);
        if (temp_s0 != NULL) {
            func_0038D4FC(temp_s0);
            func_0041A3B0(temp_s0);
        }
        M2C_FIELD(arg0, M2C_UNK **, 4) = NULL;
    }
    temp_s0_2 = M2C_FIELD(arg0, M2C_UNK **, 0);
    if (temp_s0_2 != NULL) {
        func_0038C18C(temp_s0_2);
        func_0041A3B0(temp_s0_2);
        M2C_FIELD(arg0, M2C_UNK **, 0) = NULL;
    }
}
