#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ScalesEntity.h"

M2C_UNK EntityStateMachine_draw(s32);

void ScalesEntity_draw(ScalesEntity *self) {
    EntityStateMachine_draw((s32)self->states);
}
