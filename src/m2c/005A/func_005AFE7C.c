#include "common.h"

int func_005AFE7C(u16 *p, u16 v)
{
    int i;
    for (i = 0; i < 8; ++i)
        if (*p++ == v)
            return 0;
    return 1;
}
