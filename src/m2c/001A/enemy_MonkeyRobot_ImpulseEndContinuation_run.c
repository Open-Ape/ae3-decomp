#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_srb_nrm_Machine_dispatch(void *, M2C_UNK);

/* Clears the hit reaction guard and requests idle at the end of the follow-up impulse animation. */
void enemy_MonkeyRobot_ImpulseEndContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x7D2) = 0;
    zak_srb_nrm_Machine_dispatch(arg2, 6);
}
