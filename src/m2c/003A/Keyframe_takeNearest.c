#include "common.h"

/* Interpolation mode 0: no transition, the value of the nearer key. The first key is in the output already, so only
 * the second is copied. */
void Keyframe_takeNearest(u128 *out, u128 *p, int i, f32 x)
{
    p += i;
    if (!(x > 0.5f))
        *out = *p;
}
