#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Sphere_constructAt(void *, u128, u128, s32, f32);
extern s32 D_00649394;

/* Queues a sphere given by center, color and radius; drawn with the next picture. */
void DbgDraw_addSphere(s32 *arg0, s128 a, s128 b, s32 arg3, f32 size) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Sphere_constructAt(temp_s0, a, b, arg3, size);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
