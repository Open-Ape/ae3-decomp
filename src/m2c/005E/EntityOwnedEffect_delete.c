#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK EntityOwnedEffect_vtable;

/* Destroys a small effect of a stage object and frees its memory. */
void EntityOwnedEffect_delete(M2C_UNK **arg0) {
    *arg0 = &EntityOwnedEffect_vtable;
    operator_delete(arg0);
}
