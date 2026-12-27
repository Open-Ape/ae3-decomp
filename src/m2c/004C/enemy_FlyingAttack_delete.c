#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK enemy_Action_vtable;

/* Restores the base action table and frees the flying attack on virtual deletion. */
void enemy_FlyingAttack_delete(M2C_UNK **arg0) {
    *arg0 = &enemy_Action_vtable;
    operator_delete(arg0);
}
