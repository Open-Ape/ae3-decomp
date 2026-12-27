#include "common.h"
#include "game/entity/RollerHandleEntity.h"

s32 entity_existsAndIsPlayer(s32);

void RollerHandleEntity_onTouch(RollerHandleEntity *self, s32 arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        self->touched = 1;
    }
}
