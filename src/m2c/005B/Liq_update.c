#include "common.h"
#include "game/entity/Liq.h"

void Liq_update(Liq *self) {
    self->frames = (s32) (self->frames + 1);
}
