#include "common.h"
#include "m2c_macros.h"

/* Asked for medium and heavy hits in the Ready state: lets them interrupt the loader unless its protection flag is
 * set, for example during the hammer attack. */
s32 PowerLoaderHitLevel_canReact(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), u8 *, 0x6FD) ^ 1;
}
