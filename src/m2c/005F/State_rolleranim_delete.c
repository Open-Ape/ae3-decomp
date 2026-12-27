#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK State_rolleranim_vtable;

/* Destroys the state of an object whose animation follows a roller handle and frees its memory; called when it is
 * replaced or its owner goes. */
void State_rolleranim_delete(M2C_UNK **arg0) {
    *arg0 = &State_rolleranim_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
