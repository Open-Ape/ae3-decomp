#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0026E24C(M2C_UNK *, s32);              /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */

void func_0026E704(M2C_UNK **arg0, s32 arg1) {
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x54);
    func_0026E24C(temp_v0, arg1);
    *arg0 = temp_v0;
}
