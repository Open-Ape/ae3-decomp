#include "common.h"
#include "m2c_macros.h"

void bgm_stop(s32, M2C_UNK);
extern M2C_UNK **D_006981AC;

/* Stops the chosen song for the genie's dance and returns its handle. */
s32 genieSongs_stopSelected(void) {
    bgm_stop(M2C_FIELD(D_006981AC, s32 *, 0x14), 1);
    return M2C_FIELD(D_006981AC, s32 *, 0x14);
}
