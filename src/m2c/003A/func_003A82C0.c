#include "common.h"
#include "m2c_macros.h"

u16 func_003A82C0(void *arg0, s32 arg1) {
    u16 var_v0;
    u32 temp_a1;

    temp_a1 = arg1 & 0xFFFF;
    var_v0 = 0xFFFF;
    if (temp_a1 < (u16) M2C_FIELD(arg0, u16 *, 0x14)) {
        var_v0 = M2C_FIELD(((temp_a1 * 0xC) + M2C_FIELD(arg0, s32 *, 0x18)), u16 *, 6);
    }
    return var_v0;
}
