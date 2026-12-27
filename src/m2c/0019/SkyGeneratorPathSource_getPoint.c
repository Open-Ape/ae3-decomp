#include "common.h"
#include "m2c_macros.h"
#include "game/enemies/SkyGeneratorPathSource.h"

/* Returns the current node's position when the curve needs another control point. */
s128 SkyGeneratorPathSource_getPoint(SkyGeneratorPathSource *self) {
    return M2C_FIELD(*(s32 *)((self->index * 4) + M2C_FIELD(self->owner, s32 *, 0x87C)), s128 *, 0x20);
}
