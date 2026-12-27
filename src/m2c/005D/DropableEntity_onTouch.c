#include "common.h"
#include "game/entity/DropableEntity.h"

void DropableEntity_onTouch(DropableEntity *self) {
    self->touched = 1;
}
