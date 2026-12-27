#include "common.h"
#include "game/entity/ReviveExEntity.h"

void ReviveExEntity_update(ReviveExEntity *self) {
    self->updates = (s32) (self->updates + 1);
}
