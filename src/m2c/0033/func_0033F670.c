#include "common.h"
#include "m2c_macros.h"

s32 func_00350C00(s32);                             /* extern */
M2C_UNK func_003514D8(s32, M2C_UNK, s32, M2C_UNK);  /* extern */

s32 func_0033F670(s32 arg0, s32 arg1) {
    func_003514D8(arg0, 5, func_00350C00(arg1), 0);
    return arg0;
}
