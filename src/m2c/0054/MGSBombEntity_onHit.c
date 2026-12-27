#include "common.h"
#include "game/entity/MGSBombEntity.h"

extern f32 game_pictureTime;

s32 MGSBombEntity_onHit(MGSBombEntity *self) {
    self->flags = (s32) (self->flags | 1);
    self->timer = (f32) (game_pictureTime * 4.0f);
    return 1;
}
