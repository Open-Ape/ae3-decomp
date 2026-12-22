#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */

s32 func_00100958(void *arg0, s32 arg1, s32 *arg2, s32 *arg3) {
    s32 var_v0;
    void *temp_a0;

    var_v0 = -1;
    temp_a0 = arg0 + M2C_FIELD(arg0, s32 *, 0x14) + arg1;
    if (arg1 >= 0) {
        if (arg2 != NULL) {
            *arg2 = M2C_FIELD(temp_a0, s32 *, 4);
        }
        var_v0 = 0;
        if (arg3 != NULL) {
            *arg3 = M2C_FIELD(temp_a0, s32 *, 8);
        }
    }
    return var_v0;
}
