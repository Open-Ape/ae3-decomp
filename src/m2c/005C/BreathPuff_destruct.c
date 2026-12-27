#include "common.h"
#include "m2c_macros.h"
#include "game/objects/BreathPuff.h"

M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK BreathPuff_vtable;
extern M2C_UNK EntityOwnedEffect_vtable;

/* Ends one puff of fire or wind together with its states. */
void BreathPuff_destruct(BreathPuff *self) {
    M2C_UNK **temp_s0;

    self->vtable = &BreathPuff_vtable;
    temp_s0 = self->manager;
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    self->vtable = &EntityOwnedEffect_vtable;
}
