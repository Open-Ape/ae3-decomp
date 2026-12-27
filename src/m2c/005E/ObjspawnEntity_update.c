#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ObjspawnEntity.h"

M2C_UNK EntityStateMachine_update(s32);

void ObjspawnEntity_update(ObjspawnEntity *self) {
    EntityStateMachine_update((s32)self->states);
}
