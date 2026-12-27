#include "common.h"
#include "m2c_macros.h"

struct Name;

/* Prepares the finder of footstep moments for the figure of a monkey; no motion is read yet. */
void MonkeyFootSteps_construct(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = -1;
}
