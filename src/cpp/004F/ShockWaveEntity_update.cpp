#include "game/entity/ShockWaveEntity.h"

extern f32 D_00635488;
extern "C" void Entity_kill(void *);

extern "C" void ShockWaveEntity_update(ShockWaveEntity *self)
{
    self->time += D_00635488;
    f32 t = self->time / self->duration;
    self->outerRadius = (self->endRadius - self->startRadius) * t + self->startRadius;
    self->ratio = (self->endRatio - self->startRatio) * t + self->startRatio;
    self->innerRadius = self->outerRadius * self->ratio;
    if (t >= 1.0f) {
        Entity_kill(self);
    }
}
