#include "common.h"
#include "m2c_macros.h"

void *operator_new(M2C_UNK);

/* Makes the empty collision of a model when somebody asks for it for the first time. */
void ModelCollision_construct(void **arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = operator_new(0x10);
    ModelCollisionImpl_construct(temp_v0, arg1);
    *arg0 = temp_v0;
}
