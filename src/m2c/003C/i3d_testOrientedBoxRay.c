#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void vu0_subtractVectors(Vector, const Vector, const Vector);
void vu0_crossProduct(Vector, const Vector, const Vector);
void i3d_rotateIntoFrame(Vector, const Vector *, const Vector);
s32 i3d_testBoxCrossAxes(const Vector, const Vector, const Vector, const Vector *);

/* matching device: the library takes the absolute value of all four lanes on VU0. */
static inline void Absolute(Vector dst, const Vector src)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vabs.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(dst), "r"(src) : "memory");
}

/* matching device: multiply the two vectors lane by lane in vf1 through vf3. */
static inline void Product(Vector dst, const Vector a, const Vector b)
{
    __asm__ volatile(
        "lqc2 $vf1, 0(%1)\n\t"
        "lqc2 $vf2, 0(%2)\n\t"
        "vmul.xyzw $vf3, $vf1, $vf2\n\t"
        "sqc2 $vf3, 0(%0)"
        : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* Tells whether a ray hits a turned box. */
s32 i3d_testOrientedBoxRay(const Vector origin, const Vector direction, const Vector extent, const Vector *matrix)
{
    Vector product, offset, point, delta;
    vu0_subtractVectors(offset, origin, matrix[3]);
    i3d_rotateIntoFrame(delta, matrix, direction);
    i3d_rotateIntoFrame(point, matrix, offset);
    Product(product, point, delta);
    Absolute(point, point);

    /* The three axes are loaded before the first range test. */
    f32 pX = point[0];
    f32 pY = point[1];
    f32 pZ = point[2];
    f32 limitX = extent[0];
    f32 limitY = extent[1];
    f32 limitZ = extent[2];
    f32 dX = product[0];
    f32 dY = product[1];
    f32 dZ = product[2];

    if ((limitX < pX && dX >= 0.0f) ||
        (limitY < pY && dY >= 0.0f) ||
        (limitZ < pZ && dZ >= 0.0f))
        return 0;
    vu0_crossProduct(product, direction, offset);
    return i3d_testBoxCrossAxes(product, delta, extent, matrix);
}
