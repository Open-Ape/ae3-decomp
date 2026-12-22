#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_003239E8(s32);                             /* extern */

s32 func_0033FCB0(void *arg0) {
    s32 temp_t7;
    s32 var_v0;

    var_v0 = 0;
    temp_t7 = M2C_FIELD(M2C_FIELD(M2C_FIELD(arg0, void **, 4), void **, 0x40), s32 *, 4);
    if (temp_t7 != 0) {
        var_v0 = func_003239E8(temp_t7);
    }
    return var_v0;
}
