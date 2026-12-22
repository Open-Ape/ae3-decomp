#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK *);                   /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_005F771C(M2C_UNK *);                   /* extern */

void func_00381950(void *arg0) {
    M2C_UNK *temp_t7;
    M2C_UNK *temp_v0;

    temp_t7 = M2C_FIELD(arg0, M2C_UNK **, 4);
    if (temp_t7 != NULL) {
        func_0041A3B0(temp_t7);
    }
    temp_v0 = func_0041B800(0xA0);
    func_005F771C(temp_v0);
    M2C_FIELD(arg0, M2C_UNK **, 4) = temp_v0;
}
