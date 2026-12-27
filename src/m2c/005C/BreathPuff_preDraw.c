#include "common.h"
#include "m2c_macros.h"
#include "game/objects/BreathPuff.h"

M2C_UNK EntityStateMachine_preDraw(s32);

/* Lets the present state of a puff prepare for drawing. */
void BreathPuff_preDraw(BreathPuff *self) {
    EntityStateMachine_preDraw((s32)self->manager);
}
