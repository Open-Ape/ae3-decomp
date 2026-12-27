#include "common.h"
#include "m2c_macros.h"

s32 **operator_new(s32);
extern s32 **D_006999F8;

/* Makes the two frame counters that decide whether the player may be held; called when a stage is set up. */
void snapPlayer_createCounters(void) {
    s32 **p;

    p = operator_new(8);
    p[0] = NULL;
    p[1] = NULL;
    D_006999F8 = p;
}
