#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Controller_State_none_vtable;

/* Destroys the state "none" of a controller object and frees its memory. */
void Controller_State_none_delete(M2C_UNK **arg0) {
    *arg0 = &Controller_State_none_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
