#include "common.h"
#include "game/entity/GuideEntity.h"

extern f32 game_pictureTime;

void GuideEntity_update(GuideEntity *self) {
    self->time = (f32) (self->time + game_pictureTime);
}
