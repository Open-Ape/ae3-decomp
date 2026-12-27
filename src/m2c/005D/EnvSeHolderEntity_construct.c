#include "common.h"
#include "m2c_macros.h"
#include "game/entity/EnvSeHolderEntity.h"

void Entity_construct_base();
void EnvSeHolder_construct();
void MessagePipe_construct();
extern M2C_UNK EnvSeHolderEntity_vtable;
extern M2C_UNK D_00718208;

void EnvSeHolderEntity_construct(EnvSeHolderEntity *self, void *arg1) {
    Entity_construct_base(self, &D_00718208, 0x90, arg1, 5);
    *(s128 *)&self->holderName = (s128) M2C_FIELD(arg1, s128 *, 0);
    self->vtable = &EnvSeHolderEntity_vtable;
    *(s128 *)((u8 *)&self->holderName + 16) = (s128) M2C_FIELD(arg1, s128 *, 0x10);
    EnvSeHolder_construct(&self->sounds);
    self->started = 0;
    MessagePipe_construct(&self->messages[0]);
}
