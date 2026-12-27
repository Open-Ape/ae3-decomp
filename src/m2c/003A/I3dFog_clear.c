#include "common.h"
#include "m2c_macros.h"

M2C_UNK vu0_clearVector();

/* Sets fog values, probably color and the distance and strength at both ends, to zeros. No caller in the game. */
void I3dFog_clear(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    vu0_clearVector(arg0);
    M2C_FIELD(var_s0, s32 *, 0x18) = 0;
    M2C_FIELD(var_s0, s32 *, 0x1C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x10) = 0;
    M2C_FIELD(var_s0, s32 *, 0x14) = 0;
    return;
}
