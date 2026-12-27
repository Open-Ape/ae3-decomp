#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK DebugMenuAction_vtable;

/* Destroys and frees the action for the closing of the real-time demo menu. */
void StrDemoMenuClosed_delete(M2C_UNK **arg0) {
    *arg0 = &DebugMenuAction_vtable;
    operator_delete(arg0);
}
