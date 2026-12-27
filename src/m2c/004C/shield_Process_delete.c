#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK shield_Process_vtable;

/* Restores the base table and frees the shield process. */
void shield_Process_delete(M2C_UNK **arg0) {
    *arg0 = &shield_Process_vtable;
    operator_delete(arg0);
}
