#include "common.h"

extern u8 D_00698E48[];

f32 func_002EB8F0(void *);
s32 func_0036F508(void *, s32, s32);

s32 func_002F1428(void *self, f32 **ranges, s32 count)
{
    s32 found = -1;
    s32 nearest = 0;
    f32 t = func_002EB8F0(self);
    s32 i = func_0036F508(D_00698E48, 0, count);
    s32 n;

    for (n = 0; n < count; n++) {
        if (ranges[i][0] <= t && t <= ranges[i][1]) {
            found = i;
            break;
        }
        if (__builtin_fabsf(ranges[i][1] - t) < __builtin_fabsf(ranges[nearest][1] - t))
            nearest = i;
        i++;
        if (i >= count)
            i = 0;
    }
    if (found == -1)
        found = nearest;
    return found;
}
