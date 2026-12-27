#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK zak_kiz_Process_vtable;

/* Restores the camera process table and frees the object on virtual deletion. */
void zak_kiz_Process_delete(M2C_UNK **arg0) {
    *arg0 = &zak_kiz_Process_vtable;
    operator_delete(arg0);
}
