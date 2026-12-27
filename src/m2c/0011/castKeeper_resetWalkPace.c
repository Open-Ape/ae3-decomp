#include "common.h"

extern s32 D_006318B0;

/* Forgets the last pace, so that the walk with the stick starts its motion anew in the next frame. */
void castKeeper_resetWalkPace(void) {
    D_006318B0 = -1;
}
