#include "common.h"
#include "m2c_macros.h"

M2C_UNK CatchAction_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK PlayerCaught_vtable;

/* Ends the action in which the player gets caught and frees its memory. */
void PlayerCaught_delete(M2C_UNK **arg0) {
    *arg0 = &PlayerCaught_vtable;
    CatchAction_destruct_base(arg0);
    operator_delete(arg0);
}
