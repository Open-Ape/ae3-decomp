#include "common.h"
#include "m2c_macros.h"

/* True during a left or right punch or the boosted attack, but not during the punches in a jump; the target may then
 * leave the sight. */
s32 VehicleEntity_robot_keepsTargetLock(void *arg0) {
    return (u32) (M2C_FIELD(arg0, s32 *, 0x968) - 5) < 3U;
}
