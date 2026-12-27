#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ChopCameraProcess_vtable;

/* Destroys the normal view of a ChopCamera and frees its memory; called when the camera object is removed. */
void DefaultCameraProcess_delete(M2C_UNK **arg0) {
    *arg0 = &ChopCameraProcess_vtable;
    operator_delete(arg0);
}
