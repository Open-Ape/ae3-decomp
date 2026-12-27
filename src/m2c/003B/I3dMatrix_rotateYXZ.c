#include "common.h"

s32 I3dMatrix_rotateX(void *, void *, f32);
s32 I3dMatrix_rotateY(void *, void *, f32);
s32 I3dMatrix_rotateZ(void *, void *, f32);

/* Turns a matrix by three angles in radians: first around Y, then X, then Z. */
void I3dMatrix_rotateYXZ(void *dst, void *src, f32 *ang) {
    I3dMatrix_rotateY(dst, src, ang[1]);
    I3dMatrix_rotateX(dst, dst, ang[0]);
    I3dMatrix_rotateZ(dst, dst, ang[2]);
}
