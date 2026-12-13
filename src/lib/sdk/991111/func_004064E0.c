#include "common.h"
#include "m2c_macros.h"

M2C_UNK sceVu0RotMatrixX(s32, s32, f32);            /* extern */
M2C_UNK sceVu0RotMatrixY(s32, s32, f32);            /* extern */
M2C_UNK sceVu0RotMatrixZ(f32);                      /* extern */

void func_004064E0(s32 arg0, s32 arg1, void *arg2) {
    sceVu0RotMatrixZ(M2C_FIELD(arg2, f32 *, 8));
    sceVu0RotMatrixY(arg0, arg0, M2C_FIELD(arg2, f32 *, 4));
    sceVu0RotMatrixX(arg0, arg0, M2C_FIELD(arg2, f32 *, 0));
}
