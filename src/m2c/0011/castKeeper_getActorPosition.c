#include "common.h"
#include "m2c_macros.h"

/* Where an actor stands in the world; the slot must have an actor. */
s128 castKeeper_getActorPosition(s32 arg0, s32 arg1) {
    return M2C_FIELD(M2C_FIELD(((arg1 * 0x10) + arg0), void **, 0xC), s128 *, 0x40);
}
