#include "common.h"
#include "game/entity/HugeSpecterEntity.h"
void _ZdlPv(void *);
void EntityStateMachineHandle_destruct();
void MessagePipe_destruct();
s32 EntityModels_deleteAll();
void vector_free_EntityModel();
extern s32 Entity_vtable;
extern s32 HugeSpecterEntity_vtable;

void HugeSpecterEntity_destruct(HugeSpecterEntity *self)
{
    s32 temp_t7;
    void *temp_s0;
    void *temp_s0_2;

    self->vtable = &HugeSpecterEntity_vtable;
    temp_s0 = self->turnStates;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        _ZdlPv(temp_s0);
    }
    temp_s0_2 = self->states;
    if (temp_s0_2 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0_2);
        _ZdlPv(temp_s0_2);
    }
    EntityModels_deleteAll((s32)self->models, (s32)self->modelsEnd, 0);
    MessagePipe_destruct(&self->messages[0]);
    temp_t7 = (s32)self->models;
    vector_free_EntityModel(temp_t7, (s32)((s32)self->modelsLimit - temp_t7) >> 2);
    self->vtable = &Entity_vtable;
}
