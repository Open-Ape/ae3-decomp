#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceVu0RotMatrixX(s32, s32, f32);
M2C_UNK sceVu0RotMatrixY(s32, s32, f32);
M2C_UNK sceVu0RotMatrixZ(s32, s32, f32);

void sceVu0RotMatrix(s32 arg0, s32 arg1, void *arg2) {
    sceVu0RotMatrixZ(arg0, arg1, M2C_FIELD(arg2, f32 *, 8));
    sceVu0RotMatrixY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    sceVu0RotMatrixX(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
