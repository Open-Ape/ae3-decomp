#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK State_multitrigger_vtable;

/* Destroys the state of a switch that needs all of its triggers and frees its memory; called when it is replaced or
 * its owner goes. */
void State_multitrigger_delete(M2C_UNK **arg0) {
    *arg0 = &State_multitrigger_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
