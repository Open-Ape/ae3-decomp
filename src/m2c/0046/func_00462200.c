#include "common.h"
#include "m2c_macros.h"

typedef struct {
    s128 a;
    s128 b;
} Pair32;

Pair32 *func_00462200(Pair32 *first, Pair32 *last, Pair32 *out, s32 tag) {
    s32 n;

    for (n = last - first; n > 0; n--) {
        *out = *first;
        first++;
        out++;
    }
    return out;
}
