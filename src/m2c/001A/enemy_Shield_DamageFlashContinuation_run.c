#include "common.h"
#include "m2c_macros.h"

M2C_UNK shield_Machine_dispatch(s32, M2C_UNK);

/* Returns the shield to idle when its damage flash finishes. */
void enemy_Shield_DamageFlashContinuation_run(s32 arg0, s32 arg1, s32 arg2) {
    shield_Machine_dispatch(arg2, 3);
}
