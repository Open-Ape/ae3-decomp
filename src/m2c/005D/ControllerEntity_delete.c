#include "common.h"
#include "m2c_macros.h"
#include "game/entity/ControllerEntity.h"

M2C_UNK EntityStateMachineHandle_destruct();
void MessagePipe_destruct();
M2C_UNK ValueInterface_destruct();
M2C_UNK operator_delete();
M2C_UNK ControllerTrigger_destruct();
extern M2C_UNK Entity_vtable;
extern M2C_UNK ControllerEntity_vtable;

void ControllerEntity_delete(ControllerEntity *self) {
    M2C_UNK **temp_s0;
    void **temp_t7;

    self->vtable = &ControllerEntity_vtable;
    temp_s0 = (M2C_UNK **)self->states;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    temp_t7 = (void **)self->listener;
    if (temp_t7 != NULL) {
        M2C_FIELD(*temp_t7, void (**)(void **), 0xC)(temp_t7);
    }
    ValueInterface_destruct(&self->value[0]);
    MessagePipe_destruct(&self->messages[0]);
    ControllerTrigger_destruct((u8 *)self + 0x58);
    self->vtable = &Entity_vtable;
    operator_delete(self);
}
