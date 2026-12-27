#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK ConteCamera_vtable;

/* Destructor of the fixed camera of a film shoot that also frees its memory. */
void ConteCamera_delete(M2C_UNK **arg0) {
    *arg0 = &ConteCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
