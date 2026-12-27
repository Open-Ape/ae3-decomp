#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(void *, M2C_UNK);

/* Lets the movement action run again and requests the next sequence step when the attack animation finishes. */
void ShieldRobot_ImpulseAnimContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    M2C_FIELD(arg2, s8 *, 0x45A) = 0;
    zak_shi_Machine_dispatch(arg2, 6);
}
