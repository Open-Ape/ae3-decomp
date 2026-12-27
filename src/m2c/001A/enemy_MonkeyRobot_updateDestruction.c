#include "common.h"
#include "m2c_macros.h"

M2C_UNK LoosePart_update(s32);

/* Advances all nineteen loose parts while the robot is breaking apart. */
s32 enemy_MonkeyRobot_updateDestruction(s32 arg0) {
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_a0 = arg0 + (var_s0 * 0x1E0);
        var_s0 += 1;
        LoosePart_update(temp_a0 + 0x1B00);
    } while (var_s0 < 0x13);
    return 0;
}
