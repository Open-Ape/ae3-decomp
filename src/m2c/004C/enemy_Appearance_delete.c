#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;

/* Destroys the action of coming out of the water and gives its memory back. */
void enemy_Appearance_delete(M2C_UNK **arg0) {
    *arg0 = &enemy_Action_vtable;
    operator_delete(arg0);
}
