#include "common.h"
#include "m2c_macros.h"
#include "game/entity/DropableEntity.h"

M2C_UNK EntityStateMachine_interact(s32);

void DropableEntity_interact(DropableEntity *self) {
    s32 temp_t7;

    temp_t7 = (s32)self->states;
    if (temp_t7 != 0) {
        EntityStateMachine_interact(temp_t7);
    }
}
