#include "common.h"
#include "m2c_macros.h"
#include "game/entity/AntLionEntity.h"

M2C_UNK Timer_advance(void *, f32);

void AntLionEntity_update(AntLionEntity *self) {
    self->frames = (s32) (self->frames + 1);
    Timer_advance(&self->time, 1.0f);
}
