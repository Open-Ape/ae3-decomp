#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK NameMapDestroyer_vtable;

/* Destroys the visitor that deletes the motion sequences and frees its memory. */
void PathSequenceDestroyer_delete(M2C_UNK **arg0) {
    *arg0 = &NameMapDestroyer_vtable;
    operator_delete(arg0);
}
