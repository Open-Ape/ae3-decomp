typedef struct { int a, b; } Pair;
#include "common.h"

Pair *func_004FC07C(Pair *first, Pair *last, Pair *out)
{
    s32 n;
    for (n = last - first; n > 0; n--) {
        *out = *first;
        first++;
        out++;
    }
    return out;
}
