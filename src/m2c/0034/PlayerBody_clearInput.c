#include "common.h"
#include "m2c_macros.h"

void PlayerBody_clearInput(void *arg0) {
    s32 *var_t7;
    s32 var_t6;

    M2C_FIELD(arg0, s32 *, 0x46C) = 0;
    M2C_FIELD(arg0, s32 *, 0x458) = 0x270F;
    var_t6 = 3;
    M2C_FIELD(arg0, s32 *, 0x82C) = 0;
    M2C_FIELD(arg0, s32 *, 0x450) = 0;
    var_t7 = arg0 + 0x440;
    M2C_FIELD(arg0, s32 *, 0x454) = 0;
loop_1:
    *var_t7 = 0;
    var_t6 -= 1;
    var_t7 += 1;
    if (var_t6 >= 0) {
        goto loop_1;
    }
    M2C_FIELD(arg0, s32 *, 0x434) = 0;
    M2C_FIELD(arg0, s8 *, 0x438) = 0;
    return;
}
