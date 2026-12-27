#include "common.h"
#include "game/entity/parts.h"
#include "game/entity/ReviveExEntity.h"


extern const u128 D_00718280; /* "IfcReviveEx" */
void IfcReviveEx_start(void *);
void IfcReviveEx_addTouchBoxes(void *);

void ReviveExEntity_preDraw(ReviveExEntity *self)
{
    if (self->frames == 0) {
        IfcReviveEx_start(((const EntityMethods *)self->vtable)->query((Entity *)&self->vtable, D_00718280));
    }
    self->frames++;
    IfcReviveEx_addTouchBoxes(((const EntityMethods *)self->vtable)->query((Entity *)&self->vtable, D_00718280));
}
