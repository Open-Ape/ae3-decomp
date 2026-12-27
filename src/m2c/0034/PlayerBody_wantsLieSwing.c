#include "common.h"
#include "m2c_macros.h"

s32 PlayerBody_hasInput(void *, M2C_UNK);

s32 PlayerBody_wantsLieSwing(void *arg0) {
    s32 var_a0;

    var_a0 = 0;
    if (PlayerBody_hasInput(arg0, 5) != 0) {
        var_a0 = M2C_FIELD(arg0, u8 *, 0x850) != 0;
    }
    return var_a0;
}
