#include "common.h"

typedef struct {
    u8 pad[0x16];
    u16 count;
    u8 pad18[4];
    s32 *items;
} Table;

s32 func_003A8180(Table *self, u16 i)
{
    s32 r = 0;
    if (i < self->count) {
        r = self->items[i];
    }
    return r;
}

