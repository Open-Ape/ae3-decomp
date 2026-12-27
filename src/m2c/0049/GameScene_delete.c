#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK Scene_vtable;

/* Restores the base scene's virtual table and frees the scene storage through the deleting destructor slot. */
void GameScene_delete(M2C_UNK **arg0) {
    *arg0 = &Scene_vtable;
    operator_delete(arg0);
}
