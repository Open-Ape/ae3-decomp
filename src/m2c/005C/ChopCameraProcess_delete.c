#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK ChopCameraProcess_vtable;

/* Destroys the base part of a view of a ChopCamera and frees the memory. */
void ChopCameraProcess_delete(M2C_UNK **arg0) {
    *arg0 = &ChopCameraProcess_vtable;
    operator_delete(arg0);
}
