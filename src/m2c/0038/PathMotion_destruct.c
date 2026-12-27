#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityStateMachineHandle_destruct(M2C_UNK *);
M2C_UNK operator_delete(M2C_UNK *);

/* Frees the state machine and the inner data of a movement along a path; called when the stage object is deleted. */
void PathMotion_destruct(M2C_UNK **arg0) {
    M2C_UNK *temp_s0;
    M2C_UNK *temp_s1;

    temp_s1 = *arg0;
    if (temp_s1 != NULL) {
        temp_s0 = *temp_s1;
        if (temp_s0 != NULL) {
            EntityStateMachineHandle_destruct(temp_s0);
            operator_delete(temp_s0);
        }
        operator_delete(temp_s1);
    }
}
