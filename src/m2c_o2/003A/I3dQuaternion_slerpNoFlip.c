#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
f32 acosf(f32);
f32 sinf(f32);
f32 I3dQuaternion_dotProduct(const Vector, const Vector);
void I3dQuaternion_normalize(Vector, const Vector);
void I3dVector_scale(Vector, const Vector, f32);
void I3dVector_add(Vector, const Vector, const Vector);
void I3dVector_interpolate(Vector, const Vector, const Vector, f32);

/* Mixes two rotations without choosing the shorter arc, as the smooth interpolation needs it; the weight is the share
 * of the first. */
void I3dQuaternion_slerpNoFlip(Vector out, const Vector a, const Vector b, f32 t)
{
    f32 d = I3dQuaternion_dotProduct(a, b);
    if (d < -0.9f || d > 0.9f) {
        I3dVector_interpolate(out, a, b, t);
    } else {
        Vector x, y;
        f32 angle = acosf(d);
        f32 inv = 1.0f / sinf(angle);
        f32 left = sinf(angle * t) * inv;
        f32 right = sinf(angle * (1.0f - t)) * inv;
        I3dVector_scale(x, a, left);
        I3dVector_scale(y, b, right);
        I3dVector_add(out, x, y);
    }
    I3dQuaternion_normalize(out, out);
}
