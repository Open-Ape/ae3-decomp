#include "common.h"
#include "m2c_macros.h"

u16 func_00164CBC(s32 **arg0, s32 arg1) {
    u32 temp_a1;

    temp_a1 = arg1 & 0xFFFF;
    if (temp_a1 < 0x80U) {
        return M2C_FIELD(((temp_a1 * 8) + **arg0), u16 *, 4);
    }
    return 0xFFFFU;
}
