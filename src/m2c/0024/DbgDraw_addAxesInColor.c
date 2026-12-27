#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Axes_constructInColor(void *, void *, u128);
extern s32 D_00649394;

/* Queues the three axes of a matrix, all in the same color. Nobody calls it. */
void DbgDraw_addAxesInColor(s32 *arg0, void *arg1, u128 arg2) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Axes_constructInColor(temp_s0, arg1, arg2);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
