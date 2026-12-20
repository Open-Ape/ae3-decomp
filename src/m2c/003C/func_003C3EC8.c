#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003BD3B0(Vector, const Vector, const Vector);
void func_003BD450(Vector, const Vector, const Vector);
void func_003C3E00(Vector, const Vector *, const Vector);
s32 func_003C3D80(const Vector, const Vector, const Vector, const Vector *);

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

s32 func_003C3EC8(const Vector origin, const Vector direction, const Vector extent, const Vector *matrix)
{
    Vector product, offset, point, delta;
    func_003BD3B0(offset, origin, matrix[3]);
    func_003C3E00(delta, matrix, direction);
    func_003C3E00(point, matrix, offset);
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
    func_003BD450(product, direction, offset);
    return func_003C3D80(product, delta, extent, matrix);
}
