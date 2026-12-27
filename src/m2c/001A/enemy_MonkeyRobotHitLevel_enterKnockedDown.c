#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_srb_nrm_Machine_dispatch(void *, M2C_UNK);

/* Clears accumulated damage and requests the robot damage state when knockdown begins. */
s32 enemy_MonkeyRobotHitLevel_enterKnockedDown(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    zak_srb_nrm_Machine_dispatch(M2C_FIELD(arg0, void **, 4), 3);
    return 0;
}
