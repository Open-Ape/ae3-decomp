#include "common.h"

typedef struct {
    s128 q[5];
} Elem80;




Elem80 *func_005E82AC(Elem80 *first, Elem80 *last, Elem80 *result, int category)
{
    s32 n;
    for (n = last - first; n > 0; --n) {
        *result = *first;
        ++first;
        ++result;
    }
    return result;
}
