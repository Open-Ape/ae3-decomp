#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));

extern void vu0_addVectors(Vector, const Vector, const Vector);
extern void vu0_subtractVectors(Vector, const Vector, const Vector);
extern f32 vu0_dotProduct(const Vector, const Vector);
extern void vu0_normalizeVector(Vector, const Vector);
extern f32 i3d_distanceSqPointSegment(const Vector, const Vector, const Vector, f32 *);

/* Tells whether a sphere touches a cylinder with flat ends, given by base point with radius and axis. */
s32 i3d_testCylinderSphere(const Vector origin, const Vector delta, const Vector point)
{
    Vector end, direction, offset;
    /* matching device: hold both dot products in f1 while f0 reloads the radius. */
    register f32 dot asm("$f1");
    f32 radius = origin[3] + point[3];

    radius *= radius;
    if (radius < i3d_distanceSqPointSegment(point, origin, delta, NULL))
        return 0;

    vu0_addVectors(end, origin, delta);
    vu0_normalizeVector(direction, delta);
    vu0_subtractVectors(offset, origin, point);
    dot = vu0_dotProduct(direction, offset);
    if (point[3] < dot)
        return 0;

    vu0_subtractVectors(offset, point, end);
    dot = vu0_dotProduct(direction, offset);
    if (point[3] < dot)
        return 0;
    return 1;
}
