#include "common.h"
#include "m2c_macros.h"

/* Prepares the finder of footstep moments for the player figure; no motion is read yet. */
void MGSFootSteps_construct(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = -1;
}
