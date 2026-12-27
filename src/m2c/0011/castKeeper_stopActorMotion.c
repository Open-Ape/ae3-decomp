#include "common.h"
#include "m2c_macros.h"

/* Holds the motion of an actor still or lets it go on; nothing calls it. */
void castKeeper_stopActorMotion(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(M2C_FIELD(((arg1 * 0x10) + arg0), void **, 0xC), s8 *, 0x11d) = (s8) arg2;
}
