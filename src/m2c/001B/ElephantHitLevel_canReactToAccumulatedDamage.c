#include "common.h"
#include "m2c_macros.h"

/* Allows a reaction to accumulated light hits only when the guard is clear and the running damage total exceeds ten. */
s32 ElephantHitLevel_canReactToAccumulatedDamage(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x6ED) == 0) && (10.0f < M2C_FIELD(arg0, f32 *, 0x10))) {
        var_v0 = 1;
    }
    return var_v0;
}
