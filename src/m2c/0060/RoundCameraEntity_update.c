#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RoundCameraEntity.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK Timer_advance(void *, f32);

void RoundCameraEntity_update(RoundCameraEntity *self) {
    Timer_advance(&self->time, 1.0f);
    EntityStateMachine_update((s32)self->states);
}
