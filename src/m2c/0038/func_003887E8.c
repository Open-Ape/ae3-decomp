#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00387FA0(M2C_UNK *, s32, s32);         /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */

void func_003887E8(M2C_UNK **arg0, s32 arg1, s32 arg2) {
    M2C_UNK *temp_v0;

    if (*arg0 == NULL) {
        temp_v0 = func_0041B800(0xB0);
        func_00388354(temp_v0);
        *arg0 = temp_v0;
    }
    func_00387FA0(*arg0, arg1, arg2);
}
