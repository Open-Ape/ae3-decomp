#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK RAfterCamera_vtable;

/* Clears and frees the camera that follows a recorded motion. */
void RAfterCamera_delete(M2C_UNK **arg0) {
    *arg0 = &RAfterCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
