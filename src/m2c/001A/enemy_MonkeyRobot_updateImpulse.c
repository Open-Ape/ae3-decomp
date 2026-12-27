#include "common.h"
#include "m2c_macros.h"

M2C_UNK enemy_MonkeyRobot_returnToHomeLine();

/* Keeps the robot near the line through its home point during the impulse state. */
s32 enemy_MonkeyRobot_updateImpulse(void *arg0) {
    enemy_MonkeyRobot_returnToHomeLine(arg0);
    return 0;
}
