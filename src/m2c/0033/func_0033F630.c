#include "common.h"
#include "m2c_macros.h"

s32 func_00350BE8(s32);                             /* extern */
M2C_UNK func_003514D8(s32, M2C_UNK, s32, M2C_UNK);  /* extern */

s32 func_0033F630(s32 arg0, s32 arg1) {
    func_003514D8(arg0, 3, func_00350BE8(arg1), 0);
    return arg0;
}
