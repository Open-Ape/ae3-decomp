#include "common.h"

extern s32 D_0064794C;

/* Notes that a script has asked for an intro; the event at the start of the stage is only made if the counter is above
 * 0. */
void stageIntro_countRequest(void) {
    D_0064794C += 1;
}
