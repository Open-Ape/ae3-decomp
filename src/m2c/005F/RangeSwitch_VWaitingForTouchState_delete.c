#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK RangeSwitch_VWaitingForTouchState_vtable;

/* Destroys the state of a range switch that waits for a touch and frees its memory; called when it is replaced or its
 * owner goes. */
void RangeSwitch_VWaitingForTouchState_delete(M2C_UNK **arg0) {
    *arg0 = &RangeSwitch_VWaitingForTouchState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
