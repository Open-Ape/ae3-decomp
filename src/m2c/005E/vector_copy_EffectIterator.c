#include "common.h"



/* vector_copy_EffectIterator: std::copy of 4-byte elements (__copy for random-access iterators): returns the end of the output. */
s32 *vector_copy_EffectIterator(s32 *first, s32 *last, s32 *out)
{
    s32 n;
    for (n = last - first; n > 0; n--) {
        *out = *first;
        first++;
        out++;
    }
    return out;
}
