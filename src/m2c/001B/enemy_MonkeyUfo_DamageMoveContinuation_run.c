#include "common.h"
#include "m2c_macros.h"

M2C_UNK hit_level_Machine_dispatch(s32, M2C_UNK);
M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);

/* Resets the hit level and requests the impulse state after the damage move finishes. */
void enemy_MonkeyUfo_DamageMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    hit_level_Machine_dispatch(arg2 + 0x678, 2);
    zak_ape_ufo_Machine_dispatch(arg2, 6);
}
