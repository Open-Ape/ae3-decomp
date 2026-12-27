#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Box_construct(void *, void *, u128, int);
extern s32 D_00649394;

/* Queues a box given by a matrix and a color, filled (1) or as lines (0); drawn with the next picture. */
void DbgDraw_addBox(s32 *arg0, void *matrix, s128 color, s32 arg3) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Box_construct(temp_s0, matrix, color, arg3);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
