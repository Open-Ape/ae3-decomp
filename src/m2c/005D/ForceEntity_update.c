#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ForceEntity.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK ForceEntity_addSnowFlakes();

void ForceEntity_update(ForceEntity *self) {
    ForceEntity_addSnowFlakes(self);
    EntityStateMachine_update((s32)self->states);
}
