#include "common.h"
#include "m2c_macros.h"

M2C_UNK Camera_destruct_base();
M2C_UNK operator_delete(M2C_UNK **);
extern M2C_UNK StationCamera_vtable;

/* Clears and frees one of the two cameras of a StationCamera object. */
void StationCamera_delete(M2C_UNK **arg0) {
    *arg0 = &StationCamera_vtable;
    Camera_destruct_base(arg0);
    operator_delete(arg0);
}
