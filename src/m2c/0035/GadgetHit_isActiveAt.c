#include "common.h"
#include "m2c_macros.h"

/* Returns true if the motion time lies within the active interval, excluding the end, or if the attack specifies no
 * interval. */
s32 GadgetHit_isActiveAt(void *arg0, f32 fparg0) {
    s32 var_v0;
    void *var_a0;

    var_a0 = arg0 + 0x30;
    if (!(M2C_FIELD(arg0, f32 *, 0x30) >= 0.0f)) {
        var_a0 = NULL;
    }
    var_v0 = 0;
    if (var_a0 != NULL) {
        if (M2C_FIELD(var_a0, f32 *, 0) <= fparg0) {
            if (fparg0 < M2C_FIELD(var_a0, f32 *, 4)) {
                goto block_5;
            }
        }
    } else {
block_5:
        var_v0 = 1;
    }
    return var_v0;
}
