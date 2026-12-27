#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Trigger_vtable;

/* Destroys the trigger of a range switch and frees its memory; not used while it is a part of that object. */
void RangeSwitchTrigger_delete(M2C_UNK **arg0) {
    *arg0 = &Trigger_vtable;
    operator_delete(arg0);
}
