#include "common.h"
#include "m2c_macros.h"

M2C_UNK EntityState_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK DragPath_IdleState_vtable;

/* Destroys and frees the waiting state of a draggable object on a path. */
void DragPath_IdleState_delete(M2C_UNK **arg0) {
    *arg0 = &DragPath_IdleState_vtable;
    EntityState_destruct_base(arg0);
    operator_delete(arg0);
}
