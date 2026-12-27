#include "common.h"
#include "m2c_macros.h"

/* Tells whether the elephant may react to a strong hit; not while it is protected, for example during a charge. */
s32 ElephantHitLevel_canReact(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x6ED) ^ 1;
}
