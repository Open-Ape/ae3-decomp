#include "common.h"
#include "m2c_macros.h"

s32 func_0060416C(void *arg0, s32 arg1) {
    s32 (***temp_t7)(M2C_UNK, s32, s32);
    s32 var_v0;

    temp_t7 = M2C_FIELD(arg0, s32 (****)(M2C_UNK, s32, s32), 8);
    if (temp_t7 != NULL) {
        var_v0 = (**temp_t7)(temp_t7, M2C_FIELD(arg0, s32 *, 4), arg1);
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
