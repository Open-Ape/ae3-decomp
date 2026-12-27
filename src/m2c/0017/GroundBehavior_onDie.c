#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

/* Sets the same flag used for departure when the enemy receives the death event. */
s32 GroundBehavior_onDie(GroundBehavior *self) {
    M2C_FIELD(self->actor, s8 *, 0x60) = 1;
    return 0;
}
