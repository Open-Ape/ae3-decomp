#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */

void func_0026DD4C(M2C_UNK **arg0, M2C_UNK *arg1) {
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x14);
    *temp_v0 = arg1;
    func_0026D228(temp_v0);
    *arg0 = temp_v0;
}
