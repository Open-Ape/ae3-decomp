#include "common.h"
#include "game/entity/GalleryItemEntity.h"

void GalleryItemEntity_update(GalleryItemEntity *self) {
    s32 temp_t7;

    if (self->blinks != 0) {
        temp_t7 = self->blinkFrame + 1;
        self->blinkFrame = temp_t7;
        if (temp_t7 >= 0x3D) {
            self->blinkFrame = 0;
        }
    }
}
