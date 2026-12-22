#include "common.h"

typedef f32 Vector[4] __attribute__((aligned(16)));
void func_003BD2E0(s128 *, s128 *);
s32 func_003C3008(const Vector, const Vector, const Vector, const Vector, f32 *, f32 *);

/* Segment against a capsule whose radius is enlarged by the radius of the moving origin. */
s32 func_003C3B38(const Vector origin, const Vector delta, const Vector base,
                  const Vector axis, f32 *near, f32 *far)
{
    Vector enlarged;
    s32 hits;

    func_003BD2E0((s128 *)enlarged, (s128 *)base);
    enlarged[3] += origin[3];
    hits = func_003C3008(origin, delta, enlarged, axis, near, far);
    return hits;
}
