#include "common.h"
#include "m2c_macros.h"

struct Name;

/* Prepares the finder of footstep moments of a monkey, with no motion read yet; copy for derived classes, not used. */
void MonkeyFootSteps_construct_base(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0) = arg1;
    M2C_FIELD(arg0, s32 *, 4) = -1;
}
