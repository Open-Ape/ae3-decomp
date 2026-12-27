#include "common.h"
#include "m2c_macros.h"

/*
Decompilation failure:
Failed to parse instruction at _chunk_444.s line 197: vsqi.xyzw $vf16, ($vi0++)
*/
M2C_UNK vu0_rotateMatrixX(s32, s32, f32);
M2C_UNK vu0_rotateMatrixY(s32, s32, f32);
M2C_UNK vu0_rotateMatrixZ(s32, s32, f32);

/* Rotates a matrix by three angles in radians, first around z, then y, then x. No caller in the game. */
void vu0_rotateMatrixZYX(s32 arg0, s32 arg1, void *arg2) {
    vu0_rotateMatrixZ(arg0, arg1, M2C_FIELD(arg2, f32 *, 8));
    vu0_rotateMatrixY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    vu0_rotateMatrixX(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
