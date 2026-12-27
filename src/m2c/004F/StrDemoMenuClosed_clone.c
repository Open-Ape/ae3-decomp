#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK StrDemoMenuClosed_vtable;

/* Makes a copy of the action, which the debug menu keeps until the window is closed. */
void StrDemoMenuClosed_clone(void) {
    *operator_new(8) = &StrDemoMenuClosed_vtable;
}
