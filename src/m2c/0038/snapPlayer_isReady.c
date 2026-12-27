#include "common.h"
#include "m2c_macros.h"

extern M2C_UNK *D_006999F8;

/* Whether objects may already take hold of the player; true from the first frame of the stage on. */
s32 snapPlayer_isReady(void) {
    return M2C_FIELD(D_006999F8, s32 *, 4) > 0;
}
