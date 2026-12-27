#include "common.h"

extern u128 I3dQuaternion_slerpNoFlipByValue(u128, u128, f32);

/* Smooth transition between two rotations by way of two control rotations, with all quaternions in registers. No
 * caller in the game. */
u128 I3dQuaternion_squadByValue(u128 a, u128 b, u128 c, u128 d, f32 t)
{
    u128 p = I3dQuaternion_slerpNoFlipByValue(a, b, t);
    u128 q = I3dQuaternion_slerpNoFlipByValue(c, d, t);

    return I3dQuaternion_slerpNoFlipByValue(q, p, (t + t) * (1.0f - t));
}
