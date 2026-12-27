#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK operator_delete();
extern M2C_UNK DebugMenuAction_vtable;

void PlayerDebugMenu_delete(M2C_UNK **arg0) {
    *arg0 = &DebugMenuAction_vtable;
    operator_delete(arg0);
}
