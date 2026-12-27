#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/ShieldRobot.h"

M2C_UNK Puppet_draw(s32);

/* Draws the robot's puppet and invokes the attached shield's draw callback. */
s32 ShieldRobot_draw(ShieldRobot *self) {
    void **temp_a0;

    Puppet_draw((s32)self->model);
    temp_a0 = (void **)self->part8E0;
    M2C_FIELD(*temp_a0, M2C_UNK (**)(void **, void *), 0x40)(temp_a0, &self->part8E0);
    return 0;
}
