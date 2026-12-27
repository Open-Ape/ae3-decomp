#include "common.h"
#include "m2c_macros.h"

M2C_UNK LoosePart_update(s32);

/* Advances the seven loose parts while the UFO breaks apart. */
s32 enemy_MonkeyUfo_updateDestruction(s32 arg0) {
    s32 temp_a0;
    s32 var_s0;

    var_s0 = 0;
    do {
        temp_a0 = arg0 + (var_s0 * 0x1E0);
        var_s0 += 1;
        LoosePart_update(temp_a0 + 0xBF0);
    } while (var_s0 < 7);
    return 0;
}
