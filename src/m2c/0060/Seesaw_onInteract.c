#include "common.h"
#include "m2c_macros.h"
#include "game/objects/Seesaw.h"

M2C_UNK EntityStateMachine_interact(s32);

void Seesaw_onInteract(Seesaw *self) {
    EntityStateMachine_interact((s32)self->member);
}
