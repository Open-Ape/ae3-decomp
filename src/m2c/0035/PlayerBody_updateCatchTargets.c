#include "common.h"
#include "m2c_macros.h"

void AimList_updateRatings(void *, s128, s128, s32);

/* Rates the existing targets again from the player's chest, drops invalid ones and reports whether any remain. */
s32 PlayerBody_updateCatchTargets(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    AimList_updateRatings(M2C_FIELD(arg0, void **, 0x40C), M2C_FIELD(arg0, s128 *, 0x580), (s128)0, 1);
    return M2C_FIELD(M2C_FIELD(var_s0, void **, 0x40C), s32 *, 8) > 0;
}
