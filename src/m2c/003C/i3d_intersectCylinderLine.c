#include "common.h"

/* The vector operations and final load at offset 12 suggest four floats. */
typedef struct { f32 x, y, z, w; } Vec;

void vu0_scaleVector(Vec *, const Vec *, f32);
void vu0_addVectors(Vec *, const Vec *, const Vec *);
f32 vu0_dotProduct(const Vec *, const Vec *);
s32 i3d_intersectCenteredCylinderLine(s32, s32, const Vec *, const Vec *, s32, s32, f32, f32);

/* Finds where an endless line enters and leaves a cylinder that is given by its base point with radius and its axis. */
s32 i3d_intersectCylinderLine(s32 a, s32 b, const Vec *origin, const Vec *delta, s32 c, s32 d)
{
    /* matching device: match the alignment of the temporary vector. */
    Vec center __attribute__((aligned(16)));

    vu0_scaleVector(&center, delta, 0.5f);
    vu0_addVectors(&center, &center, origin);
    return i3d_intersectCenteredCylinderLine(a, b, &center, delta, c, d, __builtin_sqrtf(vu0_dotProduct(delta, delta)), origin->w);
}
