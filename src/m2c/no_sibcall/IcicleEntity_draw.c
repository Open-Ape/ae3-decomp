#include "common.h"
#include "game/entity/IcicleEntity.h"

void EntityStateMachine_draw(void *);
void shadow_addBelow(u128, s32, f32, f32);

void IcicleEntity_draw(IcicleEntity *self)
{
    EntityStateMachine_draw(self->states);
    shadow_addBelow(self->position, 0, 20.0f, 500.0f);
}
