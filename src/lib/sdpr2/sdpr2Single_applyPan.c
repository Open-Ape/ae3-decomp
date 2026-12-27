#include "common.h"

extern void sdpr2_computePan(s32, s32, s32 *, s32 *, s32 *, s32 *);
extern s32 sdpr2_getSurround(void);
extern s32 sdpr2Driver_setPan(s32, s32, s32, s32, s32);

s32 sdpr2Single_applyPan(s32 id, s32 a, s32 b)
{
    s32 p0, p1, p2, p3;

    sdpr2_computePan(a, b, &p0, &p1, &p2, &p3);
    if (sdpr2_getSurround() == 0) {
        p2 = 1;
        p3 = 1;
    }
    if (sdpr2Driver_setPan(id, p0, p1, p2, p3) == -1)
        return sdpr2Driver_setPan(id, p0, p1, p2, p3);
    return 0;
}
