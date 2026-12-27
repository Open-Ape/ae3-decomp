#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);
M2C_UNK operator_deleteArray(s32);

/* Frees the motion players of all layers. */
void MotionLayers_destruct(void *arg0) {
    s32 temp_t7;

    temp_t7 = M2C_FIELD(arg0, s32 *, 8);
    if (temp_t7 != 0) {
        operator_deleteArray(temp_t7);
    }
}
