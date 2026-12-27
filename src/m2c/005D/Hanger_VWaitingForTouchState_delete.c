#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Hanger_VWaitingForTouchState_vtable;

/* Destroys the state in which a bar waits for the player and frees its memory. */
void Hanger_VWaitingForTouchState_delete(M2C_UNK **arg0) {
    *arg0 = &Hanger_VWaitingForTouchState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
