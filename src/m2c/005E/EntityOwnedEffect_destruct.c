#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK EntityOwnedEffect_vtable;

/* Ends the base part of a small effect that belongs to a stage object. */
void EntityOwnedEffect_destruct(M2C_UNK **arg0) {
    *arg0 = &EntityOwnedEffect_vtable;
}
