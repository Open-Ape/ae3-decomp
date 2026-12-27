#include "common.h"

typedef struct {
    u8 pad[0x16];
    u16 count;
    u8 pad18[4];
    s32 *items;
} Table;

/* Returns one of the key names of a collision file, such as coll_wall, or 0 for a wrong index. */
s32 I3dCollisionData_getKeyName(Table *self, u16 i)
{
    s32 r = 0;
    if (i < self->count) {
        r = self->items[i];
    }
    return r;
}

