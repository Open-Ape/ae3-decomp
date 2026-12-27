#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK zak_shi_Process_vtable;

/* Destroys the base robot process and frees its storage. */
void zak_shi_Process_delete(M2C_UNK **arg0) {
    *arg0 = &zak_shi_Process_vtable;
    operator_delete(arg0);
}
