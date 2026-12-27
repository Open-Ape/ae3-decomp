#include "common.h"
#include "game/entity/DebugEntity.h"

s32 DebugEntity_onHit(DebugEntity *self) {
    self->hit = 1;
    return 1;
}
