#include "common.h"
#include "m2c_macros.h"

s32 func_00520004();                             /* extern */
extern M2C_UNK D_00650BB0;

s32 func_002885D8(s32 arg0, const char *arg1) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = -1;
    temp_t7 = ((s32 *)&D_00650BB0)[arg0];
    if (temp_t7 == 0) {
        goto block_2;
    }
    var_v0 = func_00520004(temp_t7, arg1);
block_2:
    return var_v0;
}
