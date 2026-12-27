#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK SceneProcess_vtable;

/* Restores the base scene process table and frees the update process when its deleting destructor runs. */
void SceneUpdateProcess_delete(M2C_UNK **arg0) {
    *arg0 = &SceneProcess_vtable;
    operator_delete(arg0);
}
