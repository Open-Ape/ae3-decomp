#include "common.h"
#include "m2c_macros.h"

/* Clears flag 0x40 in the follow camera settings while the swimming request is active. */
void PlayerSwimmingCamera_aim(s32 arg0, void *arg1) {
    M2C_FIELD(arg1, s32 *, 0x21C) = (s32) (M2C_FIELD(arg1, s32 *, 0x21C) & ~0x40);
}
