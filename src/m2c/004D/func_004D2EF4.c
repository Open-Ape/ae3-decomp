#include "common.h"
#include "m2c_macros.h"

s32 func_004D2EF4(s32 arg0, void *arg1, u32 arg2) {
    s32 var_v0;
    void *temp_a1;

    var_v0 = -1;
    if ((arg1 == arg0) && (arg2 < 0x40U)) {
        temp_a1 = M2C_FIELD(arg1, s32 *, 0x74) + (arg2 * 0x180);
        if (M2C_FIELD(temp_a1, u8 *, 0x20) != 0) {
            var_v0 = M2C_FIELD(temp_a1, s32 *, 0x2C);
        }
    }
    return var_v0;
}
