#include "common.h"

/* matching device: -O2 keeps the shared clipping exits. */
s32 func_003C4608(f32 *lo, f32 *hi, f32 slope, f32 b)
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
