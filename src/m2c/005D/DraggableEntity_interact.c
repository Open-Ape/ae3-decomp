#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DraggableEntity.h"

M2C_UNK EntityStateMachine_interact();
f32 DraggableEntity_measureGroundDistance();

void DraggableEntity_interact(DraggableEntity *self) {
    EntityStateMachine_interact((s32)self->states);
    if (self->frames == 1) {
        self->startGroundDistance = DraggableEntity_measureGroundDistance(self);
    }
    DraggableEntity_measureGroundDistance(self);
}
