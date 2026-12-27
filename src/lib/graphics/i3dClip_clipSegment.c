#include "common.h"

/* Clips the segment v0-v1 against the six planes of the homogeneous view volume
   (-w <= x,y,z <= w). Each vertex is three vec4s (position, then two optional
   attributes that are interpolated when attrB / attrC are non-NULL).
   Returns 0 when the segment lies completely outside a plane. */

extern s32 i3dClip_getSegmentCodes(f32 *v0, f32 *v1);
extern void vu0_interpolateVectors(f32 *dst, f32 *a, f32 *b, f32 t);

s32 i3dClip_clipSegment(f32 *v0, f32 *v1, void *attrB, void *attrC)
{
    s32 i;
    f32 *p;
    f32 a, b, t;
    s32 code, bit, axis;
    f32 sign;

    for (i = 5; i >= 0; i--) {
        sign = (i & 1) ? 1.0f : -1.0f;
        axis = i / 2;
        bit = 1 << i;
        p = 0;
        code = i3dClip_getSegmentCodes(v0, v1);
        if (code & (0x40 << i)) {
            if (code & bit) return 0;
            p = v0;
        } else if (code & bit) {
            p = v1;
        }
        if (p != 0) {
            a = v0[axis] + v0[3] * sign;
            b = v1[axis] + v1[3] * sign;
            t = __builtin_fabsf(a / (b - a));
            vu0_interpolateVectors(p, v1, v0, t);
            if (attrB) {
                vu0_interpolateVectors(p + 4, v1 + 4, v0 + 4, t);
            }
            if (attrC) {
                vu0_interpolateVectors(p + 8, v1 + 8, v0 + 8, t);
            }
        }
    }
    return 1;
}
