#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003BD338(Vector, const Vector, f32);
void func_003BD398(Vector, const Vector, const Vector);
f32 func_003BD470(const Vector, const Vector);
s32 func_003C2B88(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *, f32, f32);

/* Tests a moving sphere against a capsule through the cylinder that encloses the enlarged capsule. */
s32 func_003C3768(const Vector base, const Vector axis, const Vector sphere, const Vector delta)
{
    Vector center;
    f32 height;

    func_003BD338(center, axis, 0.5f);
    func_003BD398(center, center, base);
    height = __builtin_sqrtf(func_003BD470(axis, axis)) + (sphere[3] + sphere[3]);
    return func_003C2B88(sphere, delta, center, axis, 0, 0, height, base[3] + sphere[3]) != 0;
}
