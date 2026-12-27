#include "common.h"
#include "m2c_macros.h"

/* Switches the bool of this line off when the player lowers the value in the debug menu. */
void DebugMenuItemBool_decrease(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 8), s8 *, 0) = 0;
    return;
}
