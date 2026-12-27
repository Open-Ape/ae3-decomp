/* matching device: -O2 -fno-schedule-insns for instruction selection and scheduling */
#include "common.h"

typedef s128 Q;
void EntityTransform_makeMatrix();

/* Takes over position, rotation and scale of another transform and makes the matrix anew. */
void EntityTransform_copyPlacement(Q *self, const Q *src)
{
    self[0] = src[0];
    Q y = src[1];
    Q z = src[2];
    self[1] = y;
    self[2] = z;
    /* matching device: separate the copy and the tail call */
    asm volatile("");
    EntityTransform_makeMatrix(self);
}
