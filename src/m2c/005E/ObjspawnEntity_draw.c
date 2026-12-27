#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ObjspawnEntity.h"

M2C_UNK EntityStateMachine_draw(s32);

void ObjspawnEntity_draw(ObjspawnEntity *self) {
    EntityStateMachine_draw((s32)self->states);
}
