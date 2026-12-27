#include "common.h"
#include "m2c_macros.h"
#include "cinema_clock.h"

void (**filmSave_getInstance(M2C_UNK))();
void castKeeper_showActorFrame();

/* Puts all four actors into the place and motion that was recorded for this frame of the film. */
void castKeeper_showFrame(s32 *arg0, s32 arg1) {
    s32 i;
    if (arg1 < D_006A59F8->frames) {
        for (i = 0; i < 4; i++) {
            castKeeper_showActorFrame(arg0, i, arg1);
        }
    }
}
