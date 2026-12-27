#include "common.h"
#include "m2c_macros.h"
#include "game/entity/HugeSpecterEntity.h"

M2C_UNK EntityStateMachine_preDraw();
M2C_UNK EntityModels_preDraw();

void HugeSpecterEntity_preDraw(HugeSpecterEntity *self) {
    EntityStateMachine_preDraw((s32)self->states);
    EntityStateMachine_preDraw((s32)self->turnStates);
    s32 b = (s32)self->modelsEnd;
    s32 a = (s32)self->models;
    EntityModels_preDraw(a, b, 0);
}

