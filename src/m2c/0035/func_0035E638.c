#include "common.h"

s32 *func_0035E744();                       /* static */

s32 func_0035E638(u32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_v0;

    var_v0 = 0;
    var_s0 = arg1 & 0xFF;
    if (arg0 >= 2U) {
        goto block_2;
    }
    var_v0 = func_0035E190(func_0035E744(arg0), var_s0);
block_2:
    return var_v0;
}
