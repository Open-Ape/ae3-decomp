#include "common.h"

s32 func_0035DF30();                           /* static */
s32 *func_0035E744();                       /* static */

s32 func_0035E4AC(u32 arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (arg0 >= 2U) {
        goto block_2;
    }
    var_v0 = func_0035DF30(func_0035E744(arg0));
block_2:
    return var_v0;
}
