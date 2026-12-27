#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Seesaw_State_in_vtable;

/* Destroys the state of a seesaw with the player on it and frees its memory; called when it is replaced or its owner
 * goes. */
void Seesaw_State_in_delete(M2C_UNK **arg0) {
    *arg0 = &Seesaw_State_in_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
