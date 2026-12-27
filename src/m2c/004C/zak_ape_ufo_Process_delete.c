#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK zak_ape_ufo_Process_vtable;

/* Destroys the empty base of the flying saucer and gives its memory back. */
void zak_ape_ufo_Process_delete(M2C_UNK **arg0) {
    *arg0 = &zak_ape_ufo_Process_vtable;
    operator_delete(arg0);
}
