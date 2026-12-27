#include "common.h"
#include "m2c_macros.h"
#include "game/objects/State_majin_jar.h"

M2C_UNK EntityStateMachine_preDraw(s32);

/* Passes the call on to the present inner state of the jar. */
void State_majin_jar_onPreDraw(State_majin_jar *self) {
    EntityStateMachine_preDraw((s32)self->member);
}
