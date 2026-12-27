#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Cylinder_constructBetween(void *, u128, u128, u128, s32, f32);
extern s32 D_00649394;

/* Queues a cylinder that reaches from one point to another with a radius; drawn with the next picture. */
void DbgDraw_addCylinderBetween(s32 *arg0, u128 arg1, u128 arg2, u128 arg3, s32 arg4, f32 argf0) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Cylinder_constructBetween(temp_s0, arg1, arg2, arg3, arg4, argf0);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
