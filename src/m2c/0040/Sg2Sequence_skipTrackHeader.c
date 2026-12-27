#include "common.h"
#include "m2c_macros.h"

/* Skips the name and length of the track chunk when a MIDI file is opened. */
s32 Sg2Sequence_skipTrackHeader(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x60) = (s32) (M2C_FIELD(arg0, s32 *, 0x60) + 8);
    return 0;
}
