#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Triangle_construct(void *, u128, u128, u128, u128, u128, u128, s32);
extern s32 D_00649394;

/* Queues a triangle with a color for each corner; drawn with the next picture. */
void DbgDraw_addTriangle(s32 *arg0, u128 arg1, u128 arg2, u128 arg3, u128 arg4, u128 arg5, u128 arg6, s32 arg7) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Triangle_construct(temp_s0, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
