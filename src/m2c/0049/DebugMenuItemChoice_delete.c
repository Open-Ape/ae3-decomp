#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK DebugMenuItem_vtable;

/* Destroys and frees a line of the debug menu that can only be selected. */
void DebugMenuItemChoice_delete(M2C_UNK **arg0) {
    *arg0 = &DebugMenuItem_vtable;
    operator_delete(arg0);
}
