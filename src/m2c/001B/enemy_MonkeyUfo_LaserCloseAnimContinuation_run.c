#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);

/* When the hatch closes after the laser attack, the UFO requests idle. */
void enemy_MonkeyUfo_LaserCloseAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_ape_ufo_Machine_dispatch(arg2, 5);
}
