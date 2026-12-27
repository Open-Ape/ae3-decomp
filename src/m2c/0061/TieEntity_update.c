#include "common.h"
#include "m2c_macros.h"
#include "game/entity/TieEntity.h"

M2C_UNK Timer_advance(void *, f32);
M2C_UNK TieEntity_moveJoints(void *);
extern f32 game_pictureTime;

void TieEntity_update(TieEntity *self) {
    Timer_advance(&self->time, 1.0f);
    self->sensorTime = (f32) (self->sensorTime + game_pictureTime);
    Timer_advance(&self->hitTime, 1.0f);
    TieEntity_moveJoints(self);
}
