#include "common.h"
#include "m2c_macros.h"

M2C_UNK zak_zou_Machine_dispatch(s32, M2C_UNK);

/* On entering Flinching, clears accumulated damage and requests the elephant damage state. */
s32 ElephantHitLevel_enterFlinching(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x10) = 0;
    zak_zou_Machine_dispatch(M2C_FIELD(arg0, s32 *, 4), 4);
    return 0;
}
