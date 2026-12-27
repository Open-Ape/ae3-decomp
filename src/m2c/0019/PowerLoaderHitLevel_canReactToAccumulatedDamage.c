#include "common.h"
#include "m2c_macros.h"

/* Asked for light hits and for every hit while flinching or knocked down: true if the loader is unprotected and
 * quickly repeated hits total more than 10. */
s32 PowerLoaderHitLevel_canReactToAccumulatedDamage(void *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if ((M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x6FD) == 0) && (10.0f < M2C_FIELD(arg0, f32 *, 0xC))) {
        var_v0 = 1;
    }
    return var_v0;
}
