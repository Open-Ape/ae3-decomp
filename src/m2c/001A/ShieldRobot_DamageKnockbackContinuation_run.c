#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(void *, M2C_UNK);

/* Requests Encounter when the robot finishes recoiling from a hit. */
void ShieldRobot_DamageKnockbackContinuation_run(s32 arg0, s32 arg1, void *arg2) {
    zak_shi_Machine_dispatch(arg2, 3);
}
