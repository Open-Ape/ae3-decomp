#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_ape_ufo_Machine_dispatch(void *, M2C_UNK);

/* At the end of the climb after the paralyzer animation, the UFO stops rising, allows hit reactions and requests idle. */
void enemy_MonkeyUfo_ParalyzerAscentContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x713) = 0;
    M2C_FIELD(arg2, s32 *, 0x6FC) = 0;
    zak_ape_ufo_Machine_dispatch(arg2, 5);
}
