#include "common.h"
#include "game/entity/HeroSwitchEntity.h"
void MessagePipe_destruct();
s32 TrackList_delete();
void TrackList_free();
void HeroSwitchTrigger_destruct();
s32 EntityModels_deleteAll();
void vector_free_EntityModel();
extern s32 Entity_vtable;
extern s32 HeroSwitchEntity_vtable;

void HeroSwitchEntity_destruct(HeroSwitchEntity *self)
{
    s32 temp_t7;
    s32 temp_t7_2;

    self->vtable = &HeroSwitchEntity_vtable;
    EntityModels_deleteAll((s32)self->models, (s32)self->modelsEnd, 0);
    TrackList_delete((s32)self->values, (s32)self->valuesEnd, 0);
    HeroSwitchTrigger_destruct((u8 *)self + 0xF4);
    MessagePipe_destruct(&self->messages[0]);
    temp_t7 = (s32)self->values;
    TrackList_free(temp_t7, (s32)((s32)self->valuesLimit - temp_t7) >> 2);
    temp_t7_2 = (s32)self->models;
    vector_free_EntityModel(temp_t7_2, (s32)((s32)self->modelsLimit - temp_t7_2) >> 2);
    self->vtable = &Entity_vtable;
}
