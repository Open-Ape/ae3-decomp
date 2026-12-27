#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_srb_nrm_Machine_dispatch(s32, M2C_UNK);
M2C_UNK enemy_MonkeyRobot_resetSequence();

/* Resets the action sequence cursor and sends the robot into its dormant state at startup. */
s32 enemy_MonkeyRobot_start(s32 arg0, s32 arg1) {
    enemy_MonkeyRobot_resetSequence(arg0);
    zak_srb_nrm_Machine_dispatch(arg1, 5);
    return 0;
}
