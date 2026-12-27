#include "common.h"
#include "m2c_macros.h"

/* True if no monkey rides on this platform at the moment; monkeys ask before they go there. */
s32 PlatformMonkeyRide_isFree(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x50) == 0;
}
