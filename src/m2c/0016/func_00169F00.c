#include "common.h"
#include "m2c_macros.h"

s32 (***func_0015DCDC(s32, s32))(M2C_UNK);          /* extern */
s32 func_001657F8(s32);                             /* extern */
M2C_UNK func_0016A230(s32, s32);                    /* extern */

s32 func_00169F00(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_v0;

    temp_v0 = func_001657F8(0x1A0);
    if (temp_v0 != 0) {
        func_0016A230(temp_v0, arg1);
        var_v0 = temp_v0;
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
