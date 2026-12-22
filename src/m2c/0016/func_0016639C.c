#include "common.h"
#include "m2c_macros.h"

void **func_00166400();                             /* extern */

s32 func_0016639C(s32 arg0, s32 arg1, s32 arg2) {
    s32 var_t7;
    void **temp_v0;

    temp_v0 = func_00166400(arg0, arg1);
    var_t7 = 0;
    if (temp_v0 != NULL) {
        var_t7 = M2C_FIELD(*temp_v0, s32 (**)(void **, s32), 0x18)(temp_v0, arg2) & 0xFF;
    }
    return var_t7;
}
