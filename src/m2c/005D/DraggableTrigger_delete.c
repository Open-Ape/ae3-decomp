#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Trigger_vtable;

/* Destroys the on/off switch of a draggable object and frees its memory. */
void DraggableTrigger_delete(M2C_UNK **arg0) {
    *arg0 = &Trigger_vtable;
    operator_delete(arg0);
}
