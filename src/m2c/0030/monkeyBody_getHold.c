#include "common.h"
#include "name_compare.h"


int monkeyBody_getHold(u128 **p, u128 key, u128 *out)
{
    u128 *q = *p;
    int ok;
    if (sameName(key, q[2])) {
        ok = 1;
        out[0] = q[3];
        out[1] = q[4];
        out[2] = q[5];
        out[3] = q[6];
    } else
        ok = 0;
    return ok & 255;
}
