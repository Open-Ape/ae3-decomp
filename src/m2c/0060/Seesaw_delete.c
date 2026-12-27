#include "common.h"
#include "m2c_macros.h"
#include "game/objects/Seesaw.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK EntityStateMachineHandle_destruct();
M2C_UNK operator_delete();
M2C_UNK BufferedPosture_destruct();
extern M2C_UNK Seesaw_vtable;

void Seesaw_delete(Seesaw *self) {
    M2C_UNK **var_s0;
    M2C_UNK **var_s1;

    var_s1 = self;
    self->vtable = &Seesaw_vtable;
    var_s0 = (M2C_UNK **)self->member;
    if (var_s0 == NULL) {
        goto block_2;
    }
    EntityStateMachineHandle_destruct(var_s0);
    operator_delete(var_s0);
block_2:
    BufferedPosture_destruct((u8 *)var_s1 + 0x90);
    EntityState_destruct_base(var_s1);
    operator_delete(var_s1);
    return;
}
