#include "common.h"
#include "m2c_macros.h"

/* Chooses whether the motion of an actor starts again at its end; switched off for the dance or dizziness after a role
 * was given or taken away. */
void castKeeper_loopActorMotion(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(M2C_FIELD(((arg1 * 0x10) + arg0), void **, 0xC), s8 *, 0xF0) = (s8) arg2;
}
