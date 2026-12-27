#include "common.h"
#include "m2c_macros.h"

/* Prepares the finder of footstep moments for a figure, with no motion read yet; copy for derived classes, not called. */
void MGSFootSteps_construct_base(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = -1;
}
