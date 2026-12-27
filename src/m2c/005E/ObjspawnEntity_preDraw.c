#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ObjspawnEntity.h"

M2C_UNK EntityStateMachine_preDraw(s32);

void ObjspawnEntity_preDraw(ObjspawnEntity *self) {
    EntityStateMachine_preDraw((s32)self->states);
}
