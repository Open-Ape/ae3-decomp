#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dPreparedLights_setThreeVectorLights();
M2C_UNK I3dPreparedLights_setPoints();
s128 *I3dRender_allocateFromTop();

/* Makes a copy of all lights in the packet memory of the frame, in the form that drawing needs; returns it for a
 * drawing context. */
s128 *I3dLights_prepare(s32 arg0, s128 *arg1) {
    s128 *temp_v0;
    s128 *var_s1;
    s128 *var_s2;
    s32 temp_a2;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_4;
    s32 temp_a2_5;
    s32 var_s0;

    var_s1 = arg1;
    var_s0 = arg0;
    temp_v0 = I3dRender_allocateFromTop(arg0, 4);
    var_s2 = temp_v0;
    I3dPreparedLights_clear(temp_v0);
    M2C_FIELD(var_s2, s32 *, 0x38) = var_s0;
    I3dPreparedLights_setAmbient(var_s2, var_s1);
    temp_a2 = M2C_FIELD(var_s1, s32 *, 0x14);
    if (temp_a2 == 0) {
        goto block_2;
    }
    I3dPreparedLights_setDirectional(var_s2, M2C_FIELD(var_s1, u32 *, 0x10), temp_a2);
block_2:
    temp_a2_2 = M2C_FIELD(var_s1, s32 *, 0x1C);
    if (temp_a2_2 == 0) {
        goto block_4;
    }
    I3dPreparedLights_setPoints(var_s2, M2C_FIELD(var_s1, s32 *, 0x18), temp_a2_2);
block_4:
    temp_a2_3 = M2C_FIELD(var_s1, s32 *, 0x24);
    if (temp_a2_3 == 0) {
        goto block_6;
    }
    I3dPreparedLights_setSpots(var_s2, M2C_FIELD(var_s1, u32 *, 0x20), temp_a2_3);
block_6:
    temp_a2_4 = M2C_FIELD(var_s1, s32 *, 0x2C);
    if (temp_a2_4 == 0) {
        goto block_8;
    }
    I3dPreparedLights_setHemispheres(var_s2, M2C_FIELD(var_s1, u32 *, 0x28), temp_a2_4);
block_8:
    temp_a2_5 = M2C_FIELD(var_s1, s32 *, 0x34);
    if (temp_a2_5 == 0) {
        goto block_10;
    }
    I3dPreparedLights_setThreeVectorLights(var_s2, M2C_FIELD(var_s1, s32 *, 0x30), temp_a2_5);
block_10:
    return var_s2;
}
