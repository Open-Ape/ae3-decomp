#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ControllerEntity.h"

M2C_UNK EntityStateMachine_preDraw(s32);
M2C_UNK ValueInterface_drawDebug(void *);

void ControllerEntity_preDraw(ControllerEntity *self) {
    M2C_FIELD(self, u8 *, 0x5C) = (u8) M2C_FIELD(self, u8 *, 0x6C);
    EntityStateMachine_preDraw((s32)self->states);
    ValueInterface_drawDebug(&self->value[0]);
}
