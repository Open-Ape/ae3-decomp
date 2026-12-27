#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Breakable_State_none_vtable;

/* Destroys the empty state of a breakable object and frees its memory. */
void Breakable_State_none_delete(M2C_UNK **arg0) {
    *arg0 = &Breakable_State_none_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
