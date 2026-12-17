#include "common.h"

s32 func_00350784(s32 **self)
{
    s32 *p = self[16];
    if (p) {
        if (*p == 4) return 2;
        if (*p == 2) return 3;
        if (*p == 3) return 4;
        if (*p == 5) return 1;
    }
    return 0;
}
