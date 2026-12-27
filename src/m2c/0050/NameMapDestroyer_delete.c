#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK NameMapDestroyer_vtable;

/* Destructs the base of the visitors that delete the values of a list of named entries, and frees the object. */
void NameMapDestroyer_delete(M2C_UNK **arg0) {
    *arg0 = &NameMapDestroyer_vtable;
    operator_delete(arg0);
}
