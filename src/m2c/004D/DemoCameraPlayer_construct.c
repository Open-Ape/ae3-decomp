#include "common.h"
#include "m2c_macros.h"

void DemoCameraSettings_construct();

/* Prepares the player of camera motions with empty settings and without a camera. */
void DemoCameraPlayer_construct(void *arg0) {
    void *var_s0;

    var_s0 = arg0;
    DemoCameraSettings_construct(arg0 + 0x60);
    M2C_FIELD(var_s0, s8 *, 0xF0) = 0;
    M2C_FIELD(var_s0, s8 *, 0x48) = 0;
    M2C_FIELD(var_s0, s32 *, 0x4C) = 0;
    M2C_FIELD(var_s0, s32 *, 0x50) = 0;
    return;
}
