#include "common.h"
#include "m2c_macros.h"

void *ModelNode_getMatrix(s32);

void *PlayerBody_getModelMatrix(void *arg0) {
    return ModelNode_getMatrix(M2C_FIELD(M2C_FIELD(arg0, void **, 0x2E4), s32 *, 4));
}
