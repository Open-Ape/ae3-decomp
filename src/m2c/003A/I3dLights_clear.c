#include "common.h"
#include "m2c_macros.h"

M2C_UNK vu0_clearVector();

/* Sets the light parameters of the drawing library to zeros: ambient color and the lists of all kinds of lights. */
void I3dLights_clear(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    vu0_clearVector(arg0);
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 0x14) = 0;
    M2C_FIELD(var_s0, s32 *, 0x18) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x20) = 0;
    M2C_FIELD(var_s0, s32 *, 0x24) = 0;
    M2C_FIELD(var_s0, s32 *, 0x28) = 0;
    M2C_FIELD(var_s0, s32 *, 0x2C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x30) = 0;
    M2C_FIELD(var_s0, s32 *, 0x34) = 0;
    return;
}
