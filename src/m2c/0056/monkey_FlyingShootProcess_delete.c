#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK monkey_Process_vtable;

/* Destroys the shooting action of a flying monkey and frees its memory. */
void monkey_FlyingShootProcess_delete(M2C_UNK **arg0) {
    *arg0 = &monkey_Process_vtable;
    operator_delete(arg0);
}
