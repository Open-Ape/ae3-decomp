#include "common.h"
#include "m2c_macros.h"

s32 PlayerBody_skipsFrame(void *arg0) {
    s32 temp_t7;
    s32 temp_t7_2;
    s32 var_v0;

    temp_t7 = M2C_FIELD(arg0, s32 *, 0x820);
    var_v0 = 0;
    if (temp_t7 <= 0) {
        goto block_4;
    }
    M2C_FIELD(arg0, s32 *, 0x820) = (s32) (temp_t7 - 1);
    temp_t7_2 = M2C_FIELD(arg0, s32 *, 0x828) - 1;
    M2C_FIELD(arg0, s32 *, 0x828) = temp_t7_2;
    if (temp_t7_2 > 0) {
        goto block_3;
    }
    M2C_FIELD(arg0, s32 *, 0x828) = (s32) M2C_FIELD(arg0, s32 *, 0x824);
    return 0;
block_3:
    var_v0 = 1;
block_4:
    return var_v0;
}
