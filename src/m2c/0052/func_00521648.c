#include "common.h"
#include "m2c_macros.h"

s8 *func_0036D6F4();                /* extern */
s32 func_005221C4();                      /* static */

s32 func_00521648(M2C_UNK **arg0, s8 *arg1) {
    s32 var_t7;
    s8 *temp_v0;

    if (*arg1 != 0x2E) {
        goto block_3;
    }
    return func_005221C4(arg0, arg1);
block_3:
    temp_v0 = func_0036D6F4((u8 *)arg0 + 0x20, arg1);
    var_t7 = -1;
    if (temp_v0 == NULL) {
        goto block_5;
    }
    var_t7 = M2C_FIELD(temp_v0, s32 *, 0x24);
block_5:
    return var_t7;
}
