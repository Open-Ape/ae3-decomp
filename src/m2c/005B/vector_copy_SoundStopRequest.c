#include "common.h"

typedef struct {
    s128 q[5];
} Elem80;

/* Copies a range of stop requests over existing ones and returns the end of the copy. */
Elem80 *vector_copy_SoundStopRequest(Elem80 *first, Elem80 *last, Elem80 *result)
{
    s32 n;
    for (n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
