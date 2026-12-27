#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_scaleVector(Vector, const Vector, f32);
void vu0_addVectors(Vector, const Vector, const Vector);
f32 vu0_dotProduct(const Vector, const Vector);
s32 i3d_intersectCenteredCylinderLine(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *, f32, f32);

/* Tests a moving sphere against a capsule through the cylinder that encloses the enlarged capsule. */
s32 i3d_testCylinderSphereAlongLine(const Vector base, const Vector axis, const Vector sphere, const Vector delta)
{
    Vector center;
    f32 height;

    vu0_scaleVector(center, axis, 0.5f);
    vu0_addVectors(center, center, base);
    height = __builtin_sqrtf(vu0_dotProduct(axis, axis)) + (sphere[3] + sphere[3]);
    return i3d_intersectCenteredCylinderLine(sphere, delta, center, axis, 0, 0, height, base[3] + sphere[3]) != 0;
}
