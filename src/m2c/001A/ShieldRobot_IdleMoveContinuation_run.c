#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_shi_Machine_dispatch(s32, M2C_UNK);

/* Requests Idle again when the idle move finishes. */
void ShieldRobot_IdleMoveContinuation_run(s32 arg0, s32 arg1, s32 arg2) {
    zak_shi_Machine_dispatch(arg2, 5);
}
