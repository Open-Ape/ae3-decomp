#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete();
extern M2C_UNK SceneProcess_vtable;

/* Ends the part that draws the flat pictures of Ape Throw and frees its memory. */
void ApeThrowFrameScreen_delete(M2C_UNK **arg0) {
    *arg0 = &SceneProcess_vtable;
    operator_delete(arg0);
}
