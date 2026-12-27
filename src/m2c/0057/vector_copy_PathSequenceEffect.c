#include "common.h"

typedef struct {
    s128 q[5];
} Elem80;




/* Copies effect events forward one by one; used to close the gap after a removal. */
Elem80 *vector_copy_PathSequenceEffect(Elem80 *first, Elem80 *last, Elem80 *result)
{
    s32 n;
    for (n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
