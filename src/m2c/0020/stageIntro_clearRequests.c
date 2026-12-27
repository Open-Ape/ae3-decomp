#include "common.h"

extern s32 D_0064794C;

/* Forgets the wish for an intro of the last area, before the scripts of the new area run. */
void stageIntro_clearRequests(void) {
    D_0064794C = 0;
}
