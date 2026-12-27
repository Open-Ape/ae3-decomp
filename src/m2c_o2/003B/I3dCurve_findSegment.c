#include "common.h"
/* Binary search of a sorted float table: index of the key, or of the closest entry on the side the search ended. */
s32 I3dCurve_findSegment(f32 *table, s32 count, f32 key) {
    s32 lo = 0, hi = count - 1, mid, r;
    f32 d;
    do {
        mid = lo + ((hi - lo) >> 1);
        d = key - table[mid];
        r = mid;
        if (d < 0.0f) {
            hi = mid - 1;
            mid = hi < lo;
            r = hi;
        } else if (d > 0.0f) {
            lo = mid + 1;
            mid = hi < lo;
        } else {
            goto found;
        }
    } while (!mid);
    return r;
found:
    return mid;
}
