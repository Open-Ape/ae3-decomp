#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));

extern void func_003BD398(Vector, const Vector, const Vector);
extern void func_003BD3B0(Vector, const Vector, const Vector);
extern f32 func_003BD470(const Vector, const Vector);
extern void func_003BD498(Vector, const Vector);
extern f32 func_003C0C00(const Vector, const Vector, const Vector, f32 *);

s32 func_003C28D8(const Vector origin, const Vector delta, const Vector point)
{
    Vector end, direction, offset;
    /* matching device: hold both dot products in f1 while f0 reloads the radius. */
    register f32 dot asm("$f1");
    f32 radius = origin[3] + point[3];

    radius *= radius;
    if (radius < func_003C0C00(point, origin, delta, NULL))
        return 0;

    func_003BD398(end, origin, delta);
    func_003BD498(direction, delta);
    func_003BD3B0(offset, origin, point);
    dot = func_003BD470(direction, offset);
    if (point[3] < dot)
        return 0;

    func_003BD3B0(offset, point, end);
    dot = func_003BD470(direction, offset);
    if (point[3] < dot)
        return 0;
    return 1;
}
