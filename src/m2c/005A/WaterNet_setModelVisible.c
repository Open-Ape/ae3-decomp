#include "common.h"
#include "m2c_macros.h"

void ModelNode_setShown(s32, s32);

/* Shows or hides the model of the water net. */
void WaterNet_setModelVisible(void *arg0, s32 arg1) {
    ModelNode_setShown(M2C_FIELD(arg0, s32 *, 4), arg1 & 0xFF);
}
