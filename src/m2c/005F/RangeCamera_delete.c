#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK RangeCamera_vtable;

/* Destroys the camera of a range camera object and frees its memory; called when it is replaced or its owner goes. */
void RangeCamera_delete(M2C_UNK **arg0) {
    *arg0 = &RangeCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
