#include "common.h"
#include "m2c_macros.h"
#include "game/entity/HangerEntity.h"

void EntityStateMachine_update();
f32 Timer_get();
void Timer_advance(void *, f32);
void HangerEntity_updateTime(void *);

void HangerEntity_update(HangerEntity *self) {
    void *temp_s0;

    temp_s0 = &self->touchTime;
    self->frames = (s32) (self->frames + 1);
    self->historyFrame = (s32) (self->historyFrame + 1);
    HangerEntity_updateTime(self);
    EntityStateMachine_update((s32)self->states);
    Timer_advance(temp_s0, 1.0f);
    if (0.05f < Timer_get(temp_s0)) {
        (*M2C_FIELD(self, void (***)(void *, s32), 0x1A0))((u8 *)self + 0x1A0, 0);
    } else {
        (*M2C_FIELD(self, void (***)(void *, s32), 0x1A0))((u8 *)self + 0x1A0, 1);
    }
}
