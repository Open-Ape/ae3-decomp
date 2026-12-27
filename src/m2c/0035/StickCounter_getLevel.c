#include "common.h"

typedef struct {
    f32 f0;
    f32 limit;
    s32 count;
    f32 *values;
} Table;

/* Returns the highest level reached by the right stick counter, or -1 if its time or turn count falls below every
 * threshold. */
s32 StickCounter_getLevel(Table *self)
{
    s32 r = -1;
    s32 i;
    for (i = self->count - 1; i >= 0; i--) {
        if (self->values[i] <= self->limit) {
            r = i;
            break;
        }
    }
    return r;
}

