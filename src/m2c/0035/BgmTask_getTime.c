#include "common.h"
#include "m2c_macros.h"

/* Returns how long the music has been playing since its start, probably in seconds; pauses do not count. */
f32 BgmTask_getTime(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 0x14), f32 *, 0x1C);
}
