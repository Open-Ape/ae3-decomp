#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK SceneProcess_vtable;

/* Destroys a process of a scene that has only the common part and frees it. */
void SceneProcess_delete(M2C_UNK **arg0) {
    *arg0 = &SceneProcess_vtable;
    operator_delete(arg0);
}
