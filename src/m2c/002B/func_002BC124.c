#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_002BBBDC(s32, s32);                    /* extern */
s32 func_002BD32C(s32 arg0);                        /* static */

void func_002BC124(s32 arg0, s32 arg1) {
    func_002BBBDC(func_002BD32C(arg1), arg0);
}
