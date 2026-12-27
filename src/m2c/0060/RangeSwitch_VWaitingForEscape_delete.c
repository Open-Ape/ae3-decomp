#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK RangeSwitch_VWaitingForEscape_vtable;

/* Destroys the state of a range switch that is being touched and frees its memory; called when it is replaced or its
 * owner goes. */
void RangeSwitch_VWaitingForEscape_delete(M2C_UNK **arg0) {
    *arg0 = &RangeSwitch_VWaitingForEscape_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
