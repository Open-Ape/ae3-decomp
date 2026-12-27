#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;

/* Destroys the action in which the elephant throws its catch away and gives its memory back. */
void ElephantThrow_delete(M2C_UNK **arg0) {
    *arg0 = &enemy_Action_vtable;
    operator_delete(arg0);
}
