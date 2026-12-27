#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/ShieldRobot.h"

/* Advances the robot's explosion timer each frame during destruction. */
s32 ShieldRobot_updateDestruction(ShieldRobot *self) {
    void **temp_a0;

    temp_a0 = self->fourthSteps;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->fourthSteps);
    return 0;
}
