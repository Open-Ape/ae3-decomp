#include "common.h"
#include "m2c_macros.h"
#include "game/objects/State_majin_jar.h"

M2C_UNK EntityState_destruct_base(M2C_UNK **);
M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK State_majin_jar_vtable;

/* Destroys the state of the jar of the genie with its inner state machine and frees the memory. */
void State_majin_jar_delete(State_majin_jar *self) {
    M2C_UNK **temp_s0;

    self->vtable = &State_majin_jar_vtable;
    temp_s0 = (M2C_UNK **)self->member;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    EntityState_destruct_base(self);
    operator_delete(self);
}
