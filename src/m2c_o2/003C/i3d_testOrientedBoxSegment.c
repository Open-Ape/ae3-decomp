#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);
void vu0_crossProduct(Vector, const Vector, const Vector);
void i3d_rotateIntoFrame(Vector, const Vector *, const Vector);
s32 i3d_testBoxCrossAxes(const Vector, const Vector, const Vector, const Vector *);
void vu0_scaleVector(Vector, const Vector, f32);
void vu0_addVectors(Vector, const Vector, const Vector);

/* matching device: the library takes the absolute value of all four lanes on VU0. */
static inline void Absolute(Vector dst, const Vector src)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vabs.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(dst), "r"(src) : "memory");
}

/* Tells whether a segment touches a turned box. */
s32 i3d_testOrientedBoxSegment(const Vector origin, const Vector direction, const Vector extent, const Vector *matrix)
{
    Vector center, half, cross, offset, point, delta;
    vu0_scaleVector(half, direction, 0.5f);
    vu0_addVectors(center, origin, half);
    vu0_subtractVectors(offset, center, matrix[3]);
    i3d_rotateIntoFrame(delta, matrix, half);
    i3d_rotateIntoFrame(point, matrix, offset);
    Absolute(delta, delta);
    Absolute(point, point);

    /* The three axes are loaded before the first range test. */
    f32 pX = point[0];
    f32 pY = point[1];
    f32 pZ = point[2];
    f32 limitX = extent[0];
    f32 limitY = extent[1];
    f32 limitZ = extent[2];
    f32 dX = delta[0];
    f32 dY = delta[1];
    f32 dZ = delta[2];

    if (limitX + dX < pX ||
        limitY + dY < pY ||
        limitZ + dZ < pZ)
        return 0;
    vu0_crossProduct(cross, half, offset);
    return i3d_testBoxCrossAxes(cross, delta, extent, matrix);
}
