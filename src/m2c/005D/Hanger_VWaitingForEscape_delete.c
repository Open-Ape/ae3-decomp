#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Hanger_VWaitingForEscape_vtable;

/* Destroys the state in which the player hangs on the bar and frees its memory. */
void Hanger_VWaitingForEscape_delete(M2C_UNK **arg0) {
    *arg0 = &Hanger_VWaitingForEscape_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
