#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/GroundBehavior.h"

M2C_UNK enemy_ActionMachine_dispatch(void *, M2C_UNK);

/* Clears a movement setting and requests cancellation of the current move when the enemy encounters a target. */
s32 GroundBehavior_onEncounter(GroundBehavior *self) {
    self->blend = 0;
    enemy_ActionMachine_dispatch(&self->link4D4, 1);
    return 0;
}
