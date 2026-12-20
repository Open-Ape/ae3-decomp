#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003BD3B0(Vector, const Vector, const Vector);
void func_003BD450(Vector, const Vector, const Vector);
void func_003C3E00(Vector, const Vector *, const Vector);
s32 func_003C3D80(const Vector, const Vector, const Vector, const Vector *);
void func_003BD338(Vector, const Vector, f32);
void func_003BD398(Vector, const Vector, const Vector);

/* matching device: the library takes the absolute value of all four lanes on VU0. */
static inline void Absolute(Vector dst, const Vector src)
{
    __asm__ volatile(
        "lqc2 $vf4, 0(%1)\n\t"
        "vabs.xyzw $vf5, $vf4\n\t"
        "sqc2 $vf5, 0(%0)"
        : : "r"(dst), "r"(src) : "memory");
}

s32 func_003C4008(const Vector origin, const Vector direction, const Vector extent, const Vector *matrix)
{
    Vector center, half, cross, offset, point, delta;
    func_003BD338(half, direction, 0.5f);
    func_003BD398(center, origin, half);
    func_003BD3B0(offset, center, matrix[3]);
    func_003C3E00(delta, matrix, half);
    func_003C3E00(point, matrix, offset);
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
    func_003BD450(cross, half, offset);
    return func_003C3D80(cross, delta, extent, matrix);
}
