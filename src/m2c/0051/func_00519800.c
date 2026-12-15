#include "common.h"

typedef struct {
    s32 f0;
    s32 counts[1];
} Table;

s32 func_00519800(Table *t, s32 n, u8 keep)
{
    s32 best = 0;
    s32 i;
    s32 min = 0x10000;

    for (i = 0; i < n; i++) {
        s32 *c = t->counts;
        s32 v = c[i];
        if (v < min) {
            min = v;
            best = i;
        }
    }
    if (!keep) {
        s32 *c = t->counts;
        c[best]++;
    }
    return best;
}
