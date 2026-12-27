#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_srb_nrm_Machine_dispatch(void *, M2C_UNK);

/* Clears the hit reaction guard and two motion values before requesting idle at the end of the anger sequence. */
void enemy_MonkeyRobot_AngerEndContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x7D2) = 0;
    M2C_FIELD(arg2, s32 *, 0x7E0) = 0;
    M2C_FIELD(arg2, s32 *, 0x7F0) = 0;
    zak_srb_nrm_Machine_dispatch(arg2, 6);
}
