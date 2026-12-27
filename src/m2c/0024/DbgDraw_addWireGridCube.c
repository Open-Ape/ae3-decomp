#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_WireGridCube_construct(void *, void *, int, u128);
extern s32 D_00649394;

/* Queues a cube of grid lines given by a matrix, the number of parts per side and a color. Nobody calls it. */
void DbgDraw_addWireGridCube(s32 *arg0, void *arg1, int arg2, u128 arg3) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_WireGridCube_construct(temp_s0, arg1, arg2, arg3);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
