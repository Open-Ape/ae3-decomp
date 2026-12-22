#include "common.h"
#include "m2c_macros.h"

M2C_UNK (***func_00108280())(M2C_UNK, M2C_UNK);     /* extern */

s32 func_001008E0(void *arg0, s32 *arg1, s32 *arg2) {
    s32 var_v0;

    var_v0 = -1;
    if (M2C_FIELD(arg0, s32 *, 0) == 0x494656) {
        if (arg1 != NULL) {
            *arg1 = M2C_FIELD(arg0, s32 *, 8);
        }
        var_v0 = 0;
        if (arg2 != NULL) {
            *arg2 = M2C_FIELD(arg0, s32 *, 0xC);
        }
    }
    return var_v0;
}
