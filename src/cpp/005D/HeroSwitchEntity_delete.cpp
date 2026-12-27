// HeroSwitchEntity_delete: deleting destructor of the class whose vtable is at 0x006B5240 (the non-deleting copy is
// HeroSwitchEntity_destruct).
#include "game/entity/HeroSwitchEntity.h"

extern "C" {
void EntityModels_deleteAll(s32, s32, s32) throw();
void TrackList_delete(s32, s32, s32) throw();
void HeroSwitchTrigger_destruct(void *) throw();
void MessagePipe_destruct(void *) throw();
void TrackList_free(s32, s32) throw();
void vector_free_EntityModel(s32, s32) throw();
}

HeroSwitchEntity::~HeroSwitchEntity() throw()
{
    EntityModels_deleteAll((s32)models, (s32)modelsEnd, 0);
    TrackList_delete((s32)values, (s32)valuesEnd, 0);
    HeroSwitchTrigger_destruct(&trigger);
    MessagePipe_destruct(messages);
    TrackList_free((s32)values, valuesLimit - values);
    vector_free_EntityModel((s32)models, modelsLimit - models);
}
