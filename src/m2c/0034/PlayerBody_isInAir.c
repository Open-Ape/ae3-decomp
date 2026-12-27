#include "common.h"
#include "m2c_macros.h"

s32 PlayerBody_isInAir(void *arg0) {
    s32 var_v0;
    u32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, u32 *, 0x84C);
    var_v0 = 0;
    if (temp_t7 >= 2U) {
        var_v0 = temp_t7 != 5;
    }
    return var_v0;
}
