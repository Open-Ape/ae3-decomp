#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachine_destruct(void *);
M2C_UNK operator_delete(void *);

/* Copy of the destructor for derived classes: deletes all states and the state machine behind the handle. */
void EntityStateMachineHandle_destruct_base(void **arg0) {
    void *temp_s0;

    EntityStateMachine_deleteOldStates(arg0);
    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        EntityStateMachine_destruct(temp_s0);
        operator_delete(temp_s0);
    }
}
