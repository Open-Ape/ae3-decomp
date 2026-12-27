#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;

/* Ends the route action !force_move and gives back its memory. */
void monkey_RouteForceMoveProcess_delete(M2C_UNK **arg0) {
    *arg0 = &monkey_Process_vtable;
    operator_delete(arg0);
}
