#include "common.h"
#include "game/entity/RAfterCamEntity.h"

s32 entity_existsAndIsPlayer(s32);

void RAfterCamEntity_onTouch(RAfterCamEntity *self, s32 arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        *(s32 *)&self->touchTime = 0;
    }
}
