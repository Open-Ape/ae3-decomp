#include "common.h"

s32 func_0022827C(s8 *s)
{
    s32 v = 0;
    s32 i;

    for (i = 0; i < 4; i++) {
        s32 c = s[i];
        if (c == 0) {
            break;
        }
        v |= c << (i * 8);
    }
    return v;
}
