#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK gunpod_Process_vtable;

/* Destroys the empty base of the elephant's gun and gives its memory back. */
void gunpod_Process_delete(M2C_UNK **arg0) {
    *arg0 = &gunpod_Process_vtable;
    operator_delete(arg0);
}
