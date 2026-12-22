#include "common.h"
#include "m2c_macros.h"

s32 (***func_0032161C())(M2C_UNK);                  /* extern */
s32 func_003439A0(s32, M2C_UNK);                    /* extern */
s32 func_0034C8CC(void *);                          /* extern */

s32 func_00325F08(void *arg0) {
    s32 temp_s0;
    s32 var_s2;

    var_s2 = 0;
    temp_s0 = M2C_FIELD(arg0, s32 *, 4);
    if ((func_003439A0(temp_s0, 0x13) != 0) && (func_003439A0(temp_s0, 0xB) == 0)) {
        var_s2 = func_0034C8CC(arg0) == 0;
    }
    return var_s2;
}
