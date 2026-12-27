#include "common.h"

/* How visible the destroyed vehicle still is: it fades out in the last half second of the explosions. */
extern "C" f32 VehicleExplosion_getOpacity(f32 *p)
{
    f32 x = *p;
    if (x > 4.5f) {
        f32 a = 5.0f - x;
        return ((a + a) >? 0.0f) <? 1.0f;
    }
    return 1.0f;
}
