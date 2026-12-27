#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK DebugMenuAction_vtable;

/* Destroys and frees the action that runs when the debug menu of the distance scale is closed. */
void DistanceScaleMenuClosed_delete(M2C_UNK **arg0) {
    *arg0 = &DebugMenuAction_vtable;
    operator_delete(arg0);
}
