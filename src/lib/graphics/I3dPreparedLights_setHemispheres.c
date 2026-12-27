#include "common.h"

typedef struct { u128 row[3]; } Entry;
typedef struct {
    u8 pad[0x28];
    u32 count;
    Entry *items;
    u8 rest[0x8];
    void *allocator;
} Table;

s32 I3dRender_allocateFromTop(void *, s32);
void I3dVector_normalize(u128 *, const u128 *);

s32 I3dPreparedLights_setHemispheres(Table *t, u32 count, const Entry *src)
{
    t->count = count;
    if (count) {
        Entry *dst = (Entry *)I3dRender_allocateFromTop(t->allocator, count * 3);
        u32 i;
        for (i = 0; i < count; ++i) {
            I3dVector_normalize(&dst[i].row[0], &src[i].row[0]);
            dst[i].row[1] = src[i].row[1];
            dst[i].row[2] = src[i].row[2];
        }
        t->items = dst;
    } else {
        t->items = 0;
    }
    return 0;
}
