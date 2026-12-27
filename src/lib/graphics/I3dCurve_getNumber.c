#include "common.h"
typedef struct { f32 slope, intercept; } Line;
typedef struct {
    f32 high, low;
    s32 pad;
    Line *lines;
    const f32 *keys;
    s32 unk14;
    u16 count;
} Curve;
s32 I3dCurve_findSegment(const f32 *, s32, f32);

f32 I3dCurve_getNumber(Curve *curve, f32 x)
{
    s32 count = curve->count;
    const f32 *keys = curve->keys;
    s32 i;
    if (count == 0 || (i = I3dCurve_findSegment(keys, count, x)) < 0)
        return curve->low;
    if (i >= count - 1) return curve->high;
    {
        Line *line = curve->lines + i;
        return line->slope * x + line->intercept;
    }
}
