#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ObjspawnEntity.h"

M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK Entity_vtable;
extern M2C_UNK ObjspawnEntity_vtable;

void ObjspawnEntity_delete(ObjspawnEntity *self) {
    M2C_UNK **temp_s0;

    self->vtable = &ObjspawnEntity_vtable;
    temp_s0 = self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
