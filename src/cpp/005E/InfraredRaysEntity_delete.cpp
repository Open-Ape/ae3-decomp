// InfraredRaysEntity_delete: deleting destructor of the class whose vtable is at 0x006B5580 (the non-deleting copy is
// InfraredRaysEntity_destruct).
#include "game/entity/InfraredRaysEntity.h"

extern "C" {
void EntityModels_deleteAll(s32, s32, s32) throw();
void TrackList_delete(s32, s32, s32) throw();
void MessagePipe_destruct(void *) throw();
void InfraredRaysTrigger_destruct(void *) throw();
void TrackList_free(s32, s32) throw();
void vector_free_EntityModel(s32, s32) throw();
}

InfraredRaysEntity::~InfraredRaysEntity() throw()
{
    EntityModels_deleteAll((s32)models, (s32)modelsEnd, 0);
    TrackList_delete((s32)parts, (s32)partsEnd, 0);
    MessagePipe_destruct(messages);
    InfraredRaysTrigger_destruct(&trigger);
    TrackList_free((s32)parts, partsLimit - parts);
    vector_free_EntityModel((s32)models, modelsLimit - models);
}
