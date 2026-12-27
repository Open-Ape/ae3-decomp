#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK BehindCamera_vtable;

/* Destroys the camera behind the player and frees its memory. */
void BehindCamera_delete(M2C_UNK **arg0) {
    *arg0 = &BehindCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
