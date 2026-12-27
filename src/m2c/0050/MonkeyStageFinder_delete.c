#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK NameMapVisitor_vtable;

/* Destroys the searching visitor and frees its memory. */
void MonkeyStageFinder_delete(M2C_UNK **arg0) {
    *arg0 = &NameMapVisitor_vtable;
    operator_delete(arg0);
}
