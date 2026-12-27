#include "common.h"

extern s32 D_006975AC;

/* Tells a swing whether the delay since the last voice line has expired. */
s32 PlayerEffects_isVoiceDelayOver(void) {
    return D_006975AC == 0;
}
