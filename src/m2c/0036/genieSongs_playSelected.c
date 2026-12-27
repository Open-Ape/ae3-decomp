#include "common.h"
#include "m2c_macros.h"

void bgm_play(s32);
extern M2C_UNK **D_006981AC;

/* Starts the chosen song for the genie's dance and returns its handle. */
s32 genieSongs_playSelected(void) {
    bgm_play(M2C_FIELD(D_006981AC, s32 *, 0x14));
    return M2C_FIELD(D_006981AC, s32 *, 0x14);
}
