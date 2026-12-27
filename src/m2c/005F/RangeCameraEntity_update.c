#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RangeCameraEntity.h"

M2C_UNK EntityStateMachine_update(s32);
M2C_UNK Timer_advance(void *, f32);
M2C_UNK RangeCameraEntity_takeSwitchMessages(void *);

void RangeCameraEntity_update(RangeCameraEntity *self) {
    Timer_advance(&self->time, 1.0f);
    if (self->hasParts == 0) {
        EntityStateMachine_update((s32)self->states);
    }
    if (self->hasParts == 1) {
        EntityStateMachine_update((s32)self->partStates);
    }
    RangeCameraEntity_takeSwitchMessages(self);
}
