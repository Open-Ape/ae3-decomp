#include "common.h"
#include "game/entity/FogHandlerEntity.h"

void FogHandlerEntity_preDraw(FogHandlerEntity *self) {
    if (self->started == 0) {
        self->started = 1U;
    }
}
