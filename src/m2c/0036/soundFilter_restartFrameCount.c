#include "common.h"

extern s32 D_006980F8;

/* Starts to count the frames since the sounds of a stage were chosen; soundFilter_isBlockedAtStart uses the number. */
void soundFilter_restartFrameCount(void) {
    D_006980F8 = 0;
}
