#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Scene_vtable;

/* Destroys the scene object and frees its memory. */
void CharacterSelectScene_delete(M2C_UNK **arg0) {
    *arg0 = &Scene_vtable;
    operator_delete(arg0);
}
