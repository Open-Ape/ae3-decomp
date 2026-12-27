#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK VInrangeEffective_vtable;

/* Destroys the state in which a range camera is in use and frees its memory; called when it is replaced or its owner
 * goes. */
void VInrangeEffective_delete(M2C_UNK **arg0) {
    *arg0 = &VInrangeEffective_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
