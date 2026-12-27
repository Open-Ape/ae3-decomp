#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK zak_gen_Process_vtable;

/* Restores the generator process table and frees the object on virtual deletion. */
void zak_gen_Process_delete(M2C_UNK **arg0) {
    *arg0 = &zak_gen_Process_vtable;
    operator_delete(arg0);
}
