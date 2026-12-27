#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK HugeSpecter_IdleState_vtable;

/* Destroys the state in which the giant Specter does not turn and frees its memory. */
void HugeSpecter_IdleState_delete(M2C_UNK **arg0) {
    *arg0 = &HugeSpecter_IdleState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
