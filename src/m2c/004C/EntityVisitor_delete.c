#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK EntityVisitor_vtable;

/* Destroys an entity visitor and releases its storage. */
void EntityVisitor_delete(M2C_UNK **arg0) {
    *arg0 = &EntityVisitor_vtable;
    operator_delete(arg0);
}
