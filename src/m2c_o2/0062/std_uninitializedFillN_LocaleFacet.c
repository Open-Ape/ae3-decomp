#include "common.h"

/* Initializes consecutive slots with the supplied facet pointer and returns a pointer just past the filled range. */
s32 *std_uninitializedFillN_LocaleFacet(s32 *first, u32 n, const s32 *value)
{
    for (; n > 0; --n, ++first)
        *first = *value;
    return first;
}
