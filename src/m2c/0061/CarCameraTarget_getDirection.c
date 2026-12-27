#include "common.h"

void Matrix_construct(s128 *);
void RigidBody_getMatrix(void *, s128 *);

/* The direction in which the car points. */
s128 CarCameraTarget_getDirection(void **self) {
    s128 m[4];
    Matrix_construct(m);
    RigidBody_getMatrix(self[1] + 0x7C0, m);
    return m[2];
}
