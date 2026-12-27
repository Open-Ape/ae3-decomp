#include "common.h"
#include "m2c_macros.h"

M2C_UNK operator_delete(M2C_UNK **);
M2C_UNK ModelCollisionImpl_destruct(M2C_UNK **);

/* Deletes the content of the collision of a model with all its meshes, called when the model is cleared. */
void ModelCollision_destruct(M2C_UNK ***arg0) {
    M2C_UNK **temp_s0;

    temp_s0 = *arg0;
    if (temp_s0 != NULL) {
        ModelCollisionImpl_destruct(temp_s0);
        operator_delete(temp_s0);
    }
}
