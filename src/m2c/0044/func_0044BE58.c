#include "common.h"
#include "m2c_macros.h"

s32 func_0044BE58(s32 arg0, void *arg1) {
    s32 var_t4;
    s32 var_v0;
    void *temp_t7;

    var_t4 = 0;
loop_1:
    var_v0 = 0;
    temp_t7 = arg0 + (var_t4 * 0x50);
    var_t4 += 1;
    if (M2C_FIELD(temp_t7, s64 *, 0x40) != M2C_FIELD(arg1, s64 *, 0x40)) {
        if (var_t4 >= 8) {
            var_v0 = 1;
        } else {
            goto loop_1;
        }
    }
    return var_v0;
}
