#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK ChopCamera_vtable;

/* Destroys the camera of a ChopCamera object and frees its memory. */
void ChopCamera_delete(M2C_UNK **arg0) {
    *arg0 = &ChopCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
