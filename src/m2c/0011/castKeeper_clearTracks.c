#include "common.h"
#include "m2c_macros.h"

void (**filmSave_getInstance(M2C_UNK))();
void castKeeper_clearTrack();

/* Empties the recordings of all four actors; called at the start and before a film is loaded. */
void castKeeper_clearTracks(M2C_UNK *arg0) {
    s32 i;

    for (i = 0; i < 4; i++) {
        castKeeper_clearTrack(arg0, i);
    }
}
