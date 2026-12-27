#include "common.h"
#include "m2c_macros.h"

/* Returns the sector that the stream has to read next; nothing in the game calls it. */
s32 Sg2ExSt_getCurrentSector(void *arg0) {
    return M2C_FIELD(arg0, s32 *, 0x2D8) + ((u32) M2C_FIELD(arg0, u32 *, 0x248) >> 0xB);
}
