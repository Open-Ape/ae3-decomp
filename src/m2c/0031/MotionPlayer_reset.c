#include "common.h"
#include "m2c_macros.h"

s32 (***playerCamera_findInterface())(M2C_UNK);

/* Empties the queue completely, so that the next motion starts without blending. */
void *MotionPlayer_reset(void *arg0) {
    M2C_FIELD(arg0, void **, 0x148) = arg0;
    M2C_FIELD(arg0, s32 *, 0x144) = -1;
    M2C_FIELD(arg0, void **, 0x140) = arg0;
    M2C_FIELD(arg0, s32 *, 0x14C) = 0;
    M2C_FIELD(arg0, s8 *, 0x151) = 0;
    return arg0;
}
