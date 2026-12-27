#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK RangeSwitch_State_none_vtable;

/* Destroys the usual state of a stage object without special behaviour and frees its memory; called when it is
 * replaced or its owner goes. */
void RangeSwitch_State_none_delete(M2C_UNK **arg0) {
    *arg0 = &RangeSwitch_State_none_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
