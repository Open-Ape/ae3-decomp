#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK MagnetCamera_VWaitingForEscape_vtable;

/* Clears and frees the state in which a magnet camera is in use; called when the state changes. */
void MagnetCamera_VWaitingForEscape_delete(M2C_UNK **arg0) {
    *arg0 = &MagnetCamera_VWaitingForEscape_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
