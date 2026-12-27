#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK DebugPrimitive_vtable;

/* Destructor of this debug shape that also gives its memory back. */
void DebugPrimitive_WireGridCube_delete(M2C_UNK **arg0) {
    *arg0 = &DebugPrimitive_vtable;
    operator_delete(arg0);
}
