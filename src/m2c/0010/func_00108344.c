#include "common.h"
#include "m2c_macros.h"

f32 func_001082C4();                                /* extern */
void *(***func_0015DCDC(s32, s32))(M2C_UNK);        /* extern */
extern f32 D_0070C5B8;

s32 func_00108344(void) {
    s32 var_v0;

    var_v0 = 1;
    if (func_001082C4() != D_0070C5B8) {
        var_v0 = 0;
    }
    return var_v0;
}
