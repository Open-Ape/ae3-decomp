#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK DistanceScaleMenuClosed_vtable;

/* Makes a copy of the action that runs when the debug menu of the distance scale is closed. */
void DistanceScaleMenuClosed_clone(void) {
    *operator_new(8) = &DistanceScaleMenuClosed_vtable;
}
