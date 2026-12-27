#include "common.h"
#include "game/entity/SubCameraEntity.h"

void **getPlayer();

void SubCameraEntity_onTouch(SubCameraEntity *self, s32 arg1) {
    if (arg1 == getPlayer()) {
        self->touched = 1;
    }
}
