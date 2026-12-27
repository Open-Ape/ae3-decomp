#include "common.h"
#include "m2c_macros.h"

M2C_UNK PlayerState_deleteInner();
M2C_UNK operator_delete();
extern M2C_UNK PlayerState_vtable;

/* Destroys the empty state of the player and frees its memory. */
void PlayerDummy_delete(M2C_UNK **arg0) {
    *arg0 = &PlayerState_vtable;
    PlayerState_deleteInner(arg0);
    operator_delete(arg0);
}
