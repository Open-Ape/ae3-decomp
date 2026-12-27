#include "common.h"
#include "m2c_macros.h"

/* How strongly the right oar is rowed, between -2 and 2, 0 if it rests; the player's rowing motion follows it. */
f32 VehicleBoatInterface_getRightOarSpeed(void *arg0) {
    return M2C_FIELD(M2C_FIELD(arg0, void **, 4), f32 *, 0x9C4);
}
