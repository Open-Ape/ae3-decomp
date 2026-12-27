#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK SceneProcess_vtable;

/* Restores the base scene process table during destruction and leaves the object's storage allocated. */
void SceneUpdateProcess_destruct(M2C_UNK **arg0) {
    *arg0 = &SceneProcess_vtable;
}
