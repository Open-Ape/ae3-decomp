#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void I3dQuaternion_slerpNoFlip(Vector, const Vector, const Vector, f32);

/* Smooth transition between two rotations by way of two control rotations (spherical cubic interpolation); used
 * between keys of a motion. */
void I3dQuaternion_squad(Vector out, const Vector a, const Vector b, const Vector c, const Vector d, f32 t)
{
    Vector x, y;
    I3dQuaternion_slerpNoFlip(x, a, b, t);
    /* Reuse a shared input only when all four components compare equal to themselves. */
    if (!(c == d && c[3] == c[3] && c[0] == c[0] && c[1] == c[1] && c[2] == c[2])) {
        I3dQuaternion_slerpNoFlip(y, c, d, t);
        I3dQuaternion_slerpNoFlip(out, y, x, (t + t) * (1.0f - t));
    } else {
        I3dQuaternion_slerpNoFlip(out, c, x, (t + t) * (1.0f - t));
    }
}
