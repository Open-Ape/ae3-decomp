#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(void *, M2C_UNK);

/* Requests the next sequence step when approach movement finishes. */
void ShieldRobot_ApproachMoveContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_shi_Machine_dispatch(arg2, 6);
}
