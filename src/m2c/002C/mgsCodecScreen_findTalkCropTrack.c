#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FC0F8;

/* Finds the bar for the spoken text by name when the radio screen is loaded. */
void mgsCodecScreen_findTalkCropTrack(s32 arg0, void *arg1) {
    mgsCodecScreen_initTrack(arg1, arg0, &D_006FC0F8, 6);
}
