#include "common.h"
#include "m2c_macros.h"

M2C_UNK ShieldRobot_updateTargetAngle();

/* Updates the robot's target angle toward the player during escape. */
s32 ShieldRobot_updateEscape(void *arg0) {
    ShieldRobot_updateTargetAngle(arg0);
    return 0;
}
