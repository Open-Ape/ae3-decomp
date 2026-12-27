#include "common.h"
#include "game/entity/StationAkieEntity.h"

void StationAkieEntity_preDraw(StationAkieEntity *self) {
    s32 v = self->frames + 1;
    self->frames = v;
    Puppet_preDraw(self->actor);
    return;
}
