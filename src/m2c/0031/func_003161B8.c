#include "common.h"
#include "m2c_macros.h"

s32 func_00316174();          /* extern */

s32 func_003161B8(void *arg0, s32 arg1, u8 arg2, u8 arg3) {
    s32 temp_v0;
    s32 var_t7;
    void **temp_t7;

    if (arg2) arg1 |= 1;
    if (arg3) arg1 |= 2;
    temp_v0 = func_00316174(M2C_FIELD(arg0, void ***, 0), arg1, arg2, arg3);
    M2C_FIELD(arg0, s32 *, 4) = temp_v0;
    var_t7 = 0;
    if (temp_v0 != 0) {
        temp_t7 = M2C_FIELD(arg0, void ***, 0);
        if (temp_t7 != NULL) {
            M2C_FIELD(*temp_t7, void (**)(void **), 4)(temp_t7);
        }
        M2C_FIELD(arg0, void ***, 0) = NULL;
        var_t7 = 1;
    }
    return var_t7;
}
