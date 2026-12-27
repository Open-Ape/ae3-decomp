#include "common.h"
#include "m2c_macros.h"

/* Gives the start and the end, in sectors, of the part of a stream that repeats; nothing in the game calls it. */
s32 Sg2ExSt_getLoopSectors(void *arg0, s32 *arg1, s32 *arg2) {
    *arg1 = M2C_FIELD(arg0, s32 *, 0x38);
    *arg2 = M2C_FIELD(arg0, s32 *, 0x3C);
    return 0;
}
