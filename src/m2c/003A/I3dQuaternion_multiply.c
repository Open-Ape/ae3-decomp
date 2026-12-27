#include "common.h"

typedef struct Quat {
    f32 x, y, z, w;
} Quat;

/* Multiplies two quaternions, which joins two rotations; used for the control points of smooth rotations. */
void I3dQuaternion_multiply(Quat *out, Quat *a, Quat *b)
{
    f32 ax = a->x, ay = a->y, az = a->z, aw = a->w;
    f32 bx = b->x, by = b->y, bz = b->z, bw = b->w;

    out->x = ay * bz - az * by + aw * bx + ax * bw;
    out->y = az * bx - ax * bz + aw * by + ay * bw;
    out->z = ax * by - ay * bx + aw * bz + az * bw;
    out->w = aw * bw - ax * bx - ay * by - az * bz;
}
