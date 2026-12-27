#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK TriggerPath_VStop_vtable;

/* Destroys and frees the state in which an object waits for its trigger. */
void TriggerPath_VStop_delete(M2C_UNK **arg0) {
    *arg0 = &TriggerPath_VStop_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
