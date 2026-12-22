#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_005B9F94(M2C_UNK *);                   /* extern */

void func_00371290(M2C_UNK **arg0) {
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x28);
    func_005B9F94(temp_v0);
    *arg0 = temp_v0;
}
