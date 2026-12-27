#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK enemy_idle_Process_vtable;

/* On virtual deletion, restores the base idle process table and frees the controller. */
void enemy_Idle_delete(M2C_UNK **arg0) {
    *arg0 = &enemy_idle_Process_vtable;
    operator_delete(arg0);
}
