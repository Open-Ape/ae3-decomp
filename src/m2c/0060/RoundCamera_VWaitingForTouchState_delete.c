#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK RoundCamera_VWaitingForTouchState_vtable;

/* Clears and frees the state in which a round camera waits for the player. */
void RoundCamera_VWaitingForTouchState_delete(M2C_UNK **arg0) {
    *arg0 = &RoundCamera_VWaitingForTouchState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
