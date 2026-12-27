#include "common.h"
#include "m2c_macros.h"

M2C_UNK DbgDrawState_add(s32, s32);
M2C_UNK DebugPrimitive_WireSector_construct(void *, void *, s128, f32);
extern s32 D_00649394;

/* Queues the outline of a slice of a cylinder with a matrix, a color and an opening angle in radians; shows fields of
 * view. */
void DbgDraw_addWireSector(s32 *arg0, void *arg1, s128 arg2, f32 argf0) {
    s32 temp_s0;

    temp_s0 = D_00649394;
    if (temp_s0 != 0) {
        DebugPrimitive_WireSector_construct(temp_s0, arg1, arg2, argf0);
    }
    DbgDrawState_add(*arg0, temp_s0);
}
