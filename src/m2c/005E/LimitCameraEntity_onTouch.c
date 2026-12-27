#include "common.h"
#include "game/entity/LimitCameraEntity.h"

s32 entity_existsAndIsPlayer(s32);

void LimitCameraEntity_onTouch(LimitCameraEntity *self, s32 arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        *(s32 *)&self->touchTime = 0;
    }
}
