#include "common.h"
#include "m2c_macros.h"

M2C_UNK CameraRequest_destruct_base();
M2C_UNK operator_delete();
extern M2C_UNK CatchCamera_vtable;

/* Takes the view of a catch off the player's camera and frees its memory. */
void CatchCamera_delete(M2C_UNK **arg0) {
    *arg0 = &CatchCamera_vtable;
    CameraRequest_destruct_base(arg0);
    operator_delete(arg0);
}
