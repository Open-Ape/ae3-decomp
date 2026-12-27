#include "common.h"



/* Writes the same component pointer several times into new memory when the component list of a locale grows; returns
 * the end. */
s32 *std_uninitializedFillN_LocaleFacetIterator(s32 *first, u32 n, const s32 *value)
{
    for (; n > 0; --n, ++first)
        *first = *value;
    return first;
}
