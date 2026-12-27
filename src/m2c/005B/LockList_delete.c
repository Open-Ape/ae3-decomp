#include "common.h"
#include "m2c_macros.h"

M2C_UNK AimList_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK LockList_vtable;

/* Clears a list of locked targets, as the cowboy costume uses it, and frees the object. */
void LockList_delete(M2C_UNK **arg0) {
    *arg0 = &LockList_vtable;
    AimList_destruct_base(arg0);
    operator_delete(arg0);
}
