#include "common.h"

typedef struct {
    s128 q[5];
} Elem80;




/* Library code: moves light settings to lower places to close the gap after an erase. */
Elem80 *vector_moveDown_LightParam(Elem80 *first, Elem80 *last, Elem80 *result, int category)
{
    s32 n;
    for (n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
