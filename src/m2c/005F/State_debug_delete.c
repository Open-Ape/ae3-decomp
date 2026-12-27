#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK State_debug_vtable;

/* Destroys the test state of a stage object and frees its memory; called when it is replaced or its owner goes. */
void State_debug_delete(M2C_UNK **arg0) {
    *arg0 = &State_debug_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
