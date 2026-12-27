#include "common.h"
#include "m2c_macros.h"

/* Asks the player to let go, for example when the rope is deleted. */
void PlayerGrip_requestRelease(void *arg0) {
    M2C_FIELD(M2C_FIELD(arg0, void **, 4), s8 *, 0x94) = 1;
}
