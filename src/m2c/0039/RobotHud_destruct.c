#include "common.h"
#include "m2c_macros.h"

M2C_UNK RobotDisplay_unload(s32);
s32 RobotDisplay_get(M2C_UNK);

/* Frees the pictures of the robot's display when the player leaves the robot or the robot goes away. */
void RobotHud_destruct(void) {
    RobotDisplay_unload(RobotDisplay_get(0));
}
