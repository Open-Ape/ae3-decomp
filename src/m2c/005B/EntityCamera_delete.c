#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK EntityCamera_vtable;

/* Destroys a camera that belongs to a stage object and frees its memory. */
void EntityCamera_delete(M2C_UNK **arg0) {
    *arg0 = &EntityCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
