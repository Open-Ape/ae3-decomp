#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK CarCamera_vtable;

/* Destructor of the camera behind the racing car that also frees its memory. */
void CarCamera_delete(M2C_UNK **arg0) {
    *arg0 = &CarCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
