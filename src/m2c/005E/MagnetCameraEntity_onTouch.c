#include "common.h"
#include "game/entity/MagnetCameraEntity.h"

s32 entity_existsAndIsPlayer(s32);

void MagnetCameraEntity_onTouch(MagnetCameraEntity *self, s32 arg1) {
    if (entity_existsAndIsPlayer(arg1) != 0) {
        self->touched = 1;
    }
}
