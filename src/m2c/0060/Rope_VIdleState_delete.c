#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Rope_VIdleState_vtable;

/* Clears and frees the state in which a rope waits to be thrown. */
void Rope_VIdleState_delete(M2C_UNK **arg0) {
    *arg0 = &Rope_VIdleState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
