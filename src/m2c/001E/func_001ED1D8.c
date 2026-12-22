#include "common.h"
#include "m2c_macros.h"

M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */
M2C_UNK func_004CE3E0(M2C_UNK *);                   /* extern */

void func_001ED1D8(M2C_UNK **arg0) {
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x1A0);
    func_004CE3E0(temp_v0);
    *arg0 = temp_v0;
}
