#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Eaves_State_out_vtable;

/* Destroys the state of eaves that the player does not touch and frees its memory; called when it is replaced or its
 * owner goes. */
void Eaves_State_out_delete(M2C_UNK **arg0) {
    *arg0 = &Eaves_State_out_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
