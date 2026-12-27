#include "common.h"
#include "m2c_macros.h"

M2C_UNK **operator_new(M2C_UNK);
extern M2C_UNK PlayerDebugShapeMenu_vtable;

void PlayerDebugShapeMenu_clone(void) {
    *operator_new(8) = &PlayerDebugShapeMenu_vtable;
}
