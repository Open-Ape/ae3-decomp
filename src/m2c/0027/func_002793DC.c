#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_00278D00(s32, s128, s32);              /* extern */
s32 func_00278DE8(s32, s32);                        /* extern */

void func_002793DC(s32 *arg0, s128 arg1, s32 arg2) {
    func_00278D00(*arg0, arg1, func_00278DE8(*arg0, arg2));
}
