#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK zak_btk_Process_vtable;

/* Restores the base process table and releases the object's storage on deletion. */
void zak_btk_Process_delete(M2C_UNK **arg0) {
    *arg0 = &zak_btk_Process_vtable;
    operator_delete(arg0);
}
