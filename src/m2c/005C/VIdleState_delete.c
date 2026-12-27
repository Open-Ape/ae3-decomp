#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK VIdleState_vtable;

/* Destroys the empty start state of a state machine and frees its memory. */
void VIdleState_delete(M2C_UNK **arg0) {
    *arg0 = &VIdleState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
