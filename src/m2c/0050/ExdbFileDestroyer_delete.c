#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK NameMapDestroyer_vtable;

/* Destructs the visitor that frees the records of raw table files and frees its own memory; the game only uses such
 * visitors on the stack. */
void ExdbFileDestroyer_delete(M2C_UNK **arg0) {
    *arg0 = &NameMapDestroyer_vtable;
    operator_delete(arg0);
}
