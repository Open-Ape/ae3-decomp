#include "common.h"
#include "m2c_macros.h"

s32 func_00164C38(s32 **arg0, u16 arg1, u16 arg2) {
    s32 var_v0;
    u32 temp_a1;
    void *temp_a0;

    temp_a1 = arg1 & 0xFFFF;
    var_v0 = 0;
    if (temp_a1 < 0x80U) {
        temp_a0 = **arg0 + (temp_a1 * 8);
        if (M2C_FIELD(temp_a0, s32 *, 0) != 0) {
            var_v0 = M2C_FIELD(temp_a0, u16 *, 4) == (arg2 & 0xFFFF);
        }
    }
    return var_v0;
}
