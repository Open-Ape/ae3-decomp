#include "common.h"
#include "m2c_macros.h"

/* Enters a hanger or rope into the list of things that the player may grab; ignored if all 16 places are full. */
void PlayerGrip_addTarget(void *arg0, s32 arg1) {
    s32 temp_t7;
    s32 var_t5;
    void *temp_t6;

    var_t5 = 0;
loop_1:
    temp_t7 = var_t5 * 4;
    var_t5 += 1;
    temp_t6 = temp_t7 + M2C_FIELD(arg0, s32 *, 4);
    if (M2C_FIELD(temp_t6, s32 *, 0x50) == 0) {
        M2C_FIELD(temp_t6, s32 *, 0x50) = arg1;
        return;
    }
    if (var_t5 >= 0x10) {
        return;
    }
    goto loop_1;
}
