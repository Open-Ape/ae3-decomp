// HugeSpecterEntity_delete: deleting destructor of the class whose vtable is at 0x006B5290 (the non-deleting copy is
// HugeSpecterEntity_destruct).
#include "game/entity/HugeSpecterEntity.h"

extern "C" {
void EntityStateMachineHandle_destruct(void *) throw();
void EntityModels_deleteAll(s32, s32, s32) throw();
void MessagePipe_destruct(void *) throw();
void vector_free_EntityModel(s32, s32) throw();
}

struct Item {
    ~Item() throw() { EntityStateMachineHandle_destruct(this); }
};

HugeSpecterEntity::~HugeSpecterEntity() throw()
{
    delete (Item *)turnStates;
    delete (Item *)states;
    EntityModels_deleteAll((s32)models, (s32)modelsEnd, 0);
    MessagePipe_destruct(messages);
    vector_free_EntityModel((s32)models, modelsLimit - models);
}
