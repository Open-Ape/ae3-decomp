#include "common.h"

typedef union { s128 q; f32 v[4]; } Vec;
void vu0_copyVector(s128 *, s128 *);
void i3d_intersectSphereLine(Vec *, s32, Vec *, s32, s32);

/* Finds when a sphere that moves along an endless line begins and ends to touch another sphere. */
void i3d_intersectSphereSphereAlongLine(Vec *self, s32 a, s128 *v, s32 b, s32 c)
{
    Vec tmp;
    vu0_copyVector(&tmp.q, v);
    tmp.v[3] += self->v[3];
    i3d_intersectSphereLine(self, a, &tmp, b, c);
}
