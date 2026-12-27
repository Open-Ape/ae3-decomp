#include "common.h"
#include "m2c_macros.h"

M2C_UNK ModelCollisionImpl_addPart(void *, s32, s32);

/* Adds a collision mesh to the model, tied to the node with the given name. */
void ModelCollision_addPart(s32 *arg0, s32 arg1, s32 arg2) {
    ModelCollisionImpl_addPart(*arg0, arg1, arg2);
}
