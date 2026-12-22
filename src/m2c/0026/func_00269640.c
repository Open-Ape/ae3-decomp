#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002690A8(M2C_UNK *, s32, s32);         /* extern */
M2C_UNK *func_0041B800(M2C_UNK);                    /* extern */

void func_00269640(M2C_UNK **arg0, s32 arg1, s32 arg2) {
    M2C_UNK *temp_v0;

    temp_v0 = func_0041B800(0x40);
    func_002690A8(temp_v0, arg1, arg2);
    *arg0 = temp_v0;
}
