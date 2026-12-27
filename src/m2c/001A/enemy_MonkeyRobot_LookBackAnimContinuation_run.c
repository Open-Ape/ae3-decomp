#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_srb_nrm_Machine_dispatch(void *, M2C_UNK);

/* Requests idle when the look-back animation finishes. */
void enemy_MonkeyRobot_LookBackAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_srb_nrm_Machine_dispatch(arg2, 6);
}
