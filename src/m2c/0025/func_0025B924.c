#include "common.h"
#include "m2c_macros.h"

M2C_UNK func_0025B424(s32);                         /* extern */

s32 func_0025B924(s32 arg0, s32 arg1) {
    s32 temp_t7;
    s32 var_s1;
    void *var_s0;

    var_s1 = 0;
    var_s0 = M2C_FIELD(((arg1 * 0x10) + arg0), void **, 8);
loop_1:
    if (var_s0 != NULL) {
        temp_t7 = M2C_FIELD(var_s0, s32 *, 0xC);
        var_s0 = M2C_FIELD(var_s0, void **, 4);
        if (temp_t7 != 0) {
            var_s1 += 1;
            func_0025B424(temp_t7);
            goto loop_1;
        }
    }
    return var_s1;
}
