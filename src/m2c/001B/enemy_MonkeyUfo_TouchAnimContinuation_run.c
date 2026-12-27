#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);

/* Requests idle after the UFO's player contact animation finishes. */
void enemy_MonkeyUfo_TouchAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_ape_ufo_Machine_dispatch(arg2, 5);
}
