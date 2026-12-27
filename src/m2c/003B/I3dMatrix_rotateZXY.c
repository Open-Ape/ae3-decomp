#include "common.h"

s32 I3dMatrix_rotateX(void *, void *, f32);
s32 I3dMatrix_rotateY(void *, void *, f32);
s32 I3dMatrix_rotateZ(void *, void *, f32);

/* Rotates a matrix by three angles in radians, first around z, then x, then y. No caller in the game. */
void I3dMatrix_rotateZXY(void *dst, void *src, f32 *ang) {
    I3dMatrix_rotateZ(dst, src, ang[2]);
    I3dMatrix_rotateX(dst, dst, ang[0]);
    I3dMatrix_rotateY(dst, dst, ang[1]);
}
