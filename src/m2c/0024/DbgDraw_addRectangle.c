#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Rectangle_construct(void *, void *, u128, int);
extern s32 D_00649394;

/* Queues a flat rectangle given by a matrix and a color, filled if the last argument is 1, outlined if it is 0. Nobody
 * calls it. */
void DbgDraw_addRectangle(s32 *arg0, void *arg1, u128 arg2, int arg3) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Rectangle_construct(temp_s0, arg1, arg2, arg3);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
