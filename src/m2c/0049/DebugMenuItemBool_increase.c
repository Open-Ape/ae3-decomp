#include "common.h"
#include "m2c_macros.h"

/* Switches the bool of this line on when the player raises the value in the debug menu. */
void DebugMenuItemBool_increase(void *arg0) {
    *M2C_FIELD(arg0, s8 **, 8) = 1;
}
