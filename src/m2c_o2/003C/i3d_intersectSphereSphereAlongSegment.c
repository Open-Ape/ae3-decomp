#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_copyVector(s128 *, s128 *);
s32 i3d_intersectSphereSegment(const Vector, const Vector, const Vector, f32 *, f32 *);

/* Segment against a sphere whose radius is enlarged by the radius of the moving origin. */
s32 i3d_intersectSphereSphereAlongSegment(const Vector origin, const Vector direction, const Vector sphere, f32 *near, f32 *far)
{
    Vector enlarged;
    s32 hits;

    vu0_copyVector((s128 *)enlarged, (s128 *)sphere);
    enlarged[3] += origin[3];
    hits = i3d_intersectSphereSegment(origin, direction, enlarged, near, far);
    return hits;
}
