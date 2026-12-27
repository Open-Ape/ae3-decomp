#include "common.h"
#include "game/entity/MGSMineEntity.h"

extern f32 game_pictureTime;

s32 MGSMineEntity_onHit(MGSMineEntity *self) {
    self->flags = (s32) (self->flags | 1);
    self->timer = (f32) (game_pictureTime * 4.0f);
    return 1;
}
