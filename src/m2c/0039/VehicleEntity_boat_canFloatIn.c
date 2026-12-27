#include "common.h"
#include "m2c_macros.h"

/* True if the given volume is water of any kind or lava, in which the boat floats; false without a volume. Used for
 * the splashes of the oars. */
s32 VehicleEntity_boat_canFloatIn(s32 arg0, s32 *arg1) {
    if (arg1 != NULL) {
        return (u32) (*arg1 - 1) < 4U;
    }
    return 0;
}
