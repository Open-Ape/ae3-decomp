#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
f32 I3dQuaternion_dotProduct(const Vector, const Vector);
void I3dVector_scale(Vector, const Vector, f32);
void I3dVector_interpolate(Vector, const Vector, const Vector, f32);

/* Linear blend of two quaternions along the shorter arc. */
void I3dQuaternion_lerp(Vector out, const Vector a, const Vector b, f32 t)
{
    if (I3dQuaternion_dotProduct(a, b) < 0.0f) {
        Vector negated;
        I3dVector_scale(negated, a, -1.0f);
        I3dVector_interpolate(out, negated, b, t);
    } else {
        I3dVector_interpolate(out, a, b, t);
    }
}
