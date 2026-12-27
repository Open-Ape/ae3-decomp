#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK WarpGateCamera_vtable;

/* Destroys the camera of the travel station and frees its memory; used when the screen removes it from the list of
 * cameras. */
void WarpGateCamera_delete(M2C_UNK **arg0) {
    *arg0 = &WarpGateCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
