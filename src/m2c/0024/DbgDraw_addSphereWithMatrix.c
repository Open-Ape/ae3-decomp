#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_Sphere_construct(void *, void *, u128, int);
extern s32 D_00649394;

/* Queues a sphere given by a matrix for place and size and a color; drawn with the next picture. */
void DbgDraw_addSphereWithMatrix(s32 *arg0, void *arg1, u128 arg2, int arg3) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_Sphere_construct(temp_s0, arg1, arg2, arg3);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
