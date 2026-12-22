#include "common.h"
#include "m2c_macros.h"

void *func_0038E4E0(void **arg0, s32 arg1);         /* static */

s32 func_0038F7EC(void **arg0) {
    s32 var_s1;
    s32 var_v0;
    u8 var_t7;
    void *temp_v0;

    var_s1 = 0;
    var_t7 = M2C_FIELD(*arg0, u8 *, 4);
loop_1:
    if (var_t7 != 0) {
        temp_v0 = func_0038E4E0(arg0, var_s1);
        var_s1 += 1;
        var_v0 = 1;
        if (M2C_FIELD(temp_v0, s32 *, 0xA4) == 0) {
            var_t7 = var_s1 < (s32) M2C_FIELD(*arg0, u8 *, 4);
            goto loop_1;
        }
    } else {
        var_v0 = 0;
    }
    return var_v0;
}
