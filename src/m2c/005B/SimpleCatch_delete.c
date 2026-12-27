#include "common.h"
#include "m2c_macros.h"

M2C_UNK CatchAction_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK SimpleCatch_vtable;

/* Ends the catch without an own swing and frees its memory. */
void SimpleCatch_delete(M2C_UNK **arg0) {
    *arg0 = &SimpleCatch_vtable;
    CatchAction_destruct_base(arg0);
    operator_delete(arg0);
}
