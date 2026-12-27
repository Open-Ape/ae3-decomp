#include "common.h"
#include "m2c_macros.h"

/* Notes that the player wants to leave the rope with a jump; probably unused, as nothing was found that calls it. */
void PlayerRope_requestJumpOff(void *arg0) {
    *M2C_FIELD(arg0, s8 **, 8) = 1;
}
