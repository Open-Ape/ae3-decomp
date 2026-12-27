#include "common.h"
#include "m2c_macros.h"

M2C_UNK Puppet_setPosition(s32, s32);

/* On a crossing notification, places the puppet at the supplied position and reports success. */
s32 GroundWallListener_onCross(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Puppet_setPosition(M2C_FIELD(arg0, s32 *, 0xC), arg3);
    return 1;
}
