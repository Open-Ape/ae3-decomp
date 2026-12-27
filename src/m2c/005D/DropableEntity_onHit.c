#include "common.h"
#include "game/entity/DropableEntity.h"

s32 DropableEntity_onHit(DropableEntity *self) {
    self->hit = 1;
    return 1;
}
