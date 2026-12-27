#include "common.h"
#include "m2c_macros.h"
#include "game/entity/StationCameraEntity.h"

void EntityStateMachine_preDraw(void *);
M2C_UNK StationCameraEntity_updateCamera(void *);

void StationCameraEntity_preDraw(StationCameraEntity *self) {
    self->frames = (s32) (self->frames + 1);
    self->position = (s128) self->transform.position;
    EntityStateMachine_preDraw(self->states);
    StationCameraEntity_updateCamera(self);
}
