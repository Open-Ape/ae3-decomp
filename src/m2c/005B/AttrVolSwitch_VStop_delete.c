#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK AttrVolSwitch_VStop_vtable;

/* Destroys and frees the state in which the volume stands still, when another state follows. */
void AttrVolSwitch_VStop_delete(M2C_UNK **arg0) {
    *arg0 = &AttrVolSwitch_VStop_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
