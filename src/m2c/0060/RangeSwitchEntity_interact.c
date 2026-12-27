#include "common.h"
#include "m2c_macros.h"
#include "game/entity/RangeSwitchEntity.h"

M2C_UNK EntityStateMachine_interact(s32);
M2C_UNK RangeSwitchEntity_touchAroundPlayer(void *);

void RangeSwitchEntity_interact(RangeSwitchEntity *self) {
    s32 temp_t7;
    s32 temp_t7_2;

    temp_t7 = (s32)self->extraStates;
    if (temp_t7 != 0) {
        EntityStateMachine_interact(temp_t7);
    }
    temp_t7_2 = (s32)self->states;
    if (temp_t7_2 != 0) {
        EntityStateMachine_interact(temp_t7_2);
    }
    RangeSwitchEntity_touchAroundPlayer(self);
}
