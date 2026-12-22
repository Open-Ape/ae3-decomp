#include "common.h"
#include "m2c_macros.h"

s32 func_0027F048(void *, void *);                             /* extern */

s32 func_0027F090(void *arg0, void *arg1) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(arg0, s32 *, 0x4C);
    if (temp_t7 != 0) {
        var_v0 = func_0027F048(temp_t7, arg1);
    }
    return var_v0;
}
