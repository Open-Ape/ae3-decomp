#include "common.h"

/* Cuts the parameter range of a line at one plane; the result tells whether the start or the end moved, or 0 if
 * nothing is left. */
/* matching device: -O2 keeps the shared clipping exits. */
s32 i3d_clipLineToPlane(f32 *lo, f32 *hi, f32 slope, f32 b)
{
    if (slope > 0.0f) {
        if (slope * *hi < b)
            return 0;
        if (slope * *lo < b) {
            *lo = b / slope;
            return 0x101;
        }
        return 0x100;
    }
    if (slope < 0.0f) {
        if (slope * *lo < b)
            return 0;
        if (slope * *hi < b) {
            *hi = b / slope;
            return 0x110;
        }
        return 0x100;
    }
    return b <= 0.0f;
}
