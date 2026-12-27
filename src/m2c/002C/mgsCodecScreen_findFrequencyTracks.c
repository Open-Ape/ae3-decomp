#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK D_006FC0D0;
extern M2C_UNK D_006FC0D8;

/* Finds the pictures of the radio frequency by name when the radio screen is loaded. */
void mgsCodecScreen_findFrequencyTracks(s32 arg0, void *arg1) {
    mgsCodecScreen_initTrack(arg1, arg0, &D_006FC0D0, 0x10);
    mgsCodecScreen_initTrack(arg1 + 0x10, arg0, &D_006FC0D8, 0x10);
}
