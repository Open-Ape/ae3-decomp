#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0041A3B0(M2C_UNK **);                  /* extern */
M2C_UNK func_00572ECC(M2C_UNK **);                  /* extern */

void func_00572E88(s32 arg0, s32 arg1, M2C_UNK **arg2) {
    if (arg2 != NULL) {
        func_00572ECC(arg2);
        func_0041A3B0(arg2);
    }
}
