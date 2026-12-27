#include "common.h"
#include "game/entity/InfraredRaysEntity.h"
void MessagePipe_destruct();
s32 TrackList_delete();
void TrackList_free();
s32 EntityModels_deleteAll();
void vector_free_EntityModel();
void InfraredRaysTrigger_destruct();
extern s32 Entity_vtable;
extern s32 InfraredRaysEntity_vtable;

void InfraredRaysEntity_destruct(InfraredRaysEntity *self)
{
    s32 temp_t7;
    s32 temp_t7_2;

    self->vtable = &InfraredRaysEntity_vtable;
    EntityModels_deleteAll((s32)self->models, (s32)self->modelsEnd, 0);
    TrackList_delete((s32)self->parts, (s32)self->partsEnd, 0);
    MessagePipe_destruct(&self->messages[0]);
    InfraredRaysTrigger_destruct((u8 *)self + 0x190);
    temp_t7 = (s32)self->parts;
    TrackList_free(temp_t7, (s32)((s32)self->partsLimit - temp_t7) >> 2);
    temp_t7_2 = (s32)self->models;
    vector_free_EntityModel(temp_t7_2, (s32)((s32)self->modelsLimit - temp_t7_2) >> 2);
    self->vtable = &Entity_vtable;
}
