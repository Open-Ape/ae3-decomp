#include "common.h"
#include "m2c_macros.h"
#include "game/objects/BreathPuff.h"

M2C_UNK EntityStateMachine_draw(s32);

/* Lets the present state of a puff draw. */
void BreathPuff_draw(BreathPuff *self) {
    EntityStateMachine_draw((s32)self->manager);
}
