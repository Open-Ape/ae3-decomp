#include "common.h"

s32 I3dMatrix_rotateX(void *, void *, f32);
s32 I3dMatrix_rotateY(void *, void *, f32);
s32 I3dMatrix_rotateZ(void *, void *, f32);

/* Turns a matrix by three angles in radians: first around Y, then Z, then X. */
void I3dMatrix_rotateYZX(void *dst, void *src, f32 *ang) {
    I3dMatrix_rotateY(dst, src, ang[1]);
    I3dMatrix_rotateZ(dst, dst, ang[2]);
    I3dMatrix_rotateX(dst, dst, ang[0]);
}
