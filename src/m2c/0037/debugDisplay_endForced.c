#include "common.h"

extern s32 D_006999B8;

/* Ends a stretch in which debug drawing happens even with the debug display off. */
void debugDisplay_endForced(void) {
    D_006999B8 -= 1;
}
