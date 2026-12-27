#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Axes_construct(void *, void *);
extern s32 D_00649394;

/* Queues the three axes of a matrix in red, green and blue; drawn with the next picture. */
void DbgDraw_addAxes(s32 *arg0, void *arg1) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Axes_construct(temp_s0, arg1);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
