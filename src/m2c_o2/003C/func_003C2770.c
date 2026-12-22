#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003BD2E0(s128 *, s128 *);
s32 func_003C26C8(const Vector, const Vector, const Vector, f32 *, f32 *);

/* Segment against a sphere whose radius is enlarged by the radius of the moving origin. */
s32 func_003C2770(const Vector origin, const Vector direction, const Vector sphere, f32 *near, f32 *far)
{
    Vector enlarged;
    s32 hits;

    func_003BD2E0((s128 *)enlarged, (s128 *)sphere);
    enlarged[3] += origin[3];
    hits = func_003C26C8(origin, direction, enlarged, near, far);
    return hits;
}
