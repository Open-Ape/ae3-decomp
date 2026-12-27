#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);
M2C_UNK enemy_MonkeyUfo_resetSequence();

/* Resets the sequence cursor and sends the UFO into its dormant state at startup. */
s32 enemy_MonkeyUfo_start(s32 arg0, void *arg1) {
    enemy_MonkeyUfo_resetSequence(arg0);
    zak_ape_ufo_Machine_dispatch(arg1, 4);
    return 0;
}
