#include "common.h"
#include "m2c_macros.h"

M2C_UNK I3dMatrix_rotateX(s32, s32, f32);
M2C_UNK I3dMatrix_rotateY(s32, s32, f32);
M2C_UNK I3dMatrix_rotateZ(s32, s32, f32);
extern M2C_UNK (*D_00745F80)(s32);

/* Turns a matrix by three angles in radians: first around X, then Z, then Y. */
void I3dMatrix_rotateXZY(s32 arg0, s32 arg1, void *arg2) {
    I3dMatrix_rotateX(arg0, arg1, M2C_FIELD(arg2, f32 *, 0));
    I3dMatrix_rotateZ(arg0, arg0, M2C_FIELD(arg2, f32 *, 8));
    I3dMatrix_rotateY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
}
