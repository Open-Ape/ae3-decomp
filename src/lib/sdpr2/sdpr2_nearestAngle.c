#include "common.h"

s32 sdpr2_nearestAngle(s32 cur, s32 target)
{
    cur -= target % 360;
    if ((cur >= 0 ? cur : -cur) > 180) {
        if (cur > 0)
            cur -= 360;
        else if (cur < 0)
            cur += 360;
    }
    return (target + cur + 720) % 720;
}
