#include "common.h"
#include "m2c_macros.h"

M2C_UNK vu0_interpolateVectors(s32, s32, void *, f32);
void I3dQuaternion_slerp(u128 *, const u128 *, const u128 *, f32);

/* Mixes two postures: rotation on the shorter arc, position and scale in a straight line; the weight is the share of
 * the first. */
void I3dPosture_blend(s32 arg0, s32 arg1, void *arg2, f32 fparg0) {
    I3dQuaternion_slerp(arg0 + 0x10, arg1 + 0x10, arg2 + 0x10, fparg0);
    vu0_interpolateVectors(arg0, arg1, arg2, fparg0);
    vu0_interpolateVectors(arg0 + 0x20, arg1 + 0x20, arg2 + 0x20, fparg0);
}
