#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base(M2C_UNK **);
M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK **);
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK TriggerPathBehavior_vtable;

void TriggerPathBehavior_delete(M2C_UNK **arg0) {
    M2C_UNK **temp_s0;

    M2C_FIELD(arg0, M2C_UNK **, 0) = &TriggerPathBehavior_vtable;
    temp_s0 = M2C_FIELD(arg0, M2C_UNK ***, 0x44);
    if (temp_s0 != NULL) {
        EntityStateMachineHandle_destruct(temp_s0);
        operator_delete(temp_s0);
    }
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
