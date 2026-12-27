#include "common.h"
#include "m2c_macros.h"

/* Allows the accumulated hit reaction only with the flag clear and more than ten damage accumulated. */
s32 enemy_MonkeyUfoHitLevel_canReactToAccumulatedDamage(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x713) == 0) && (10.0f < M2C_FIELD(arg0, f32 *, 0xC))) {
        var_v0 = 1;
    }
    return var_v0;
}
