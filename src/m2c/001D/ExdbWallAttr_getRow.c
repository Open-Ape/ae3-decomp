#include "common.h"
#include "m2c_macros.h"

/* Settings of the material with this number, for example for the sound and the dust of steps; the index is not checked. */
s32 ExdbWallAttr_getRow(void **arg0, s32 arg1) {
    s32 var_v0;
    void *temp_a0;

    temp_a0 = *arg0;
    var_v0 = 0;
    if (temp_a0 != NULL) {
        var_v0 = M2C_FIELD(temp_a0, s32 *, 4) + (arg1 << 8);
    }
    return var_v0;
}
