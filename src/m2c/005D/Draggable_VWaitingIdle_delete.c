#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK Draggable_VWaitingIdle_vtable;

/* Destroys the waiting state of a draggable object and frees its memory. */
void Draggable_VWaitingIdle_delete(M2C_UNK **arg0) {
    *arg0 = &Draggable_VWaitingIdle_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
