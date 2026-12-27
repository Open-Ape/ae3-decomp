#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK PlayerDebugMenu_vtable;

void PlayerDebugMenu_clone(void) {
    *operator_new(8) = &PlayerDebugMenu_vtable;
}
